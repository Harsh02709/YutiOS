#include "apps/dialog.h"
#include <yuti/home.h>

/* Plain XPM2 keeps even a worst-case drawing within a RAM text file.
 * Read exactly this profile: 80 x 48, one symbol per pixel, fixed palette. */
enum { W = 80, H = 48, HISTORY = 16 };
static const uint32_t palette[] = {
    0xfff7e9, 0x24212a, 0x78727a, 0xaf453e, 0xe87842, 0xecbb4d,
    0x78985e, 0x25817e, 0x456897, 0x87649f, 0xd78392
};
static const char symbols[] = ".+-:;=*@&%$";
enum { COLORS = sizeof symbols - 1 };
_Static_assert(COLORS == sizeof palette / sizeof *palette, "palette symbols");
_Static_assert(32 + COLORS * 12 + (W + 1) * H <= FS_TEXT_MAX, "XPM2 size");

struct image { uint8_t pixels[W * H]; };
static struct image history[HISTORY], pending, saved;
static int current, back, forward;
static char path[FS_PATH_MAX + 1];
static char file[FS_TEXT_MAX + 1];
static enum { PENCIL, STRAIGHT, FILL, ERASE, RECTANGLE, TOOL_COUNT } tool;
static int ink = 1, radius, last_x, last_y;
static bool drawing;
static enum { CANVAS, VIEW, OPEN, SAVE_AS, REPLACE, DISCARD, QUIT } mode;
static struct dialog modal;

static bool dirty(void) {
    return memcmp(&history[current], &saved, sizeof saved) != 0;
}

/* One undo step per gesture. Keep previews separate until release. */
static void finish(void) {
    if (!drawing) return;
    drawing = false;
    if (!memcmp(&history[current], &pending, sizeof pending)) return;
    current = (current + 1) % HISTORY;
    history[current] = pending;
    if (back < HISTORY-1) ++back;
    forward = 0;
}

static void undo(void) {
    if (!back) return;
    --back;
    ++forward;
    current = (current + HISTORY-1) % HISTORY;
}

static void redo(void) {
    if (!forward) return;
    --forward;
    ++back;
    current = (current + 1) % HISTORY;
}

static void clear_canvas(void) {
    memset(&pending, 0, sizeof pending);
    drawing = true;
    finish();
}

static void stamp(int x, int y) {
    for (int dy = -radius; dy <= radius; ++dy)
        for (int dx = -radius; dx <= radius; ++dx) {
            if (dx*dx + dy*dy > radius*(radius+1)) continue;
            if (x+dx >= 0 && x+dx < W && y+dy >= 0 && y+dy < H)
                pending.pixels[(y+dy)*W + x+dx] = tool == ERASE ? 0 : ink;
        }
}

/* Join consecutive PS/2 points, including packets separated by many cells. */
static void segment(int a, int b, int x, int y) {
    int sx = a < x ? 1 : -1, sy = b < y ? 1 : -1;
    int dx = (x-a)*sx, dy = (b-y)*sy, error = dx + dy;
    for (;;) {
        if (a >= 0 && a < W && b >= 0 && b < H) stamp(a, b);
        if (a == x && b == y) break;
        int twice = error*2;
        if (twice >= dy) { error += dy; a += sx; }
        if (twice <= dx) { error += dx; b += sy; }
    }
}

static void stroke(int x, int y) {
    if (tool == STRAIGHT || tool == RECTANGLE) {
        pending = history[current];
        if (tool == STRAIGHT) segment(last_x, last_y, x, y);
        else {
            segment(last_x, last_y, x, last_y);
            segment(last_x, last_y, last_x, y);
            segment(x, last_y, x, y);
            segment(last_x, y, x, y);
        }
    } else {
        segment(last_x, last_y, x, y);
        last_x = x;
        last_y = y;
    }
}

/* Mark on enqueue so each pixel occupies at most one slot, even in a loop. */
static void bucket(int start) {
    static uint16_t queue[W * H];
    uint8_t *pixels = pending.pixels;
    int old = pixels[start];
    if (old == ink) return;
    pixels[start] = ink;
    queue[0] = start;
    int count = 1;
    for (int i = 0; i < count; i++) {
        int p = queue[i];
        int adjacent[] = {p%W ? p-1 : p, p%W < W-1 ? p+1 : p, p-W, p+W};
        for (int j = 0; j < 4; j++) {
            int n = adjacent[j];
            if (n >= 0 && n < W*H && pixels[n] == old) {
                pixels[n] = ink;
                queue[count++] = n;
            }
        }
    }
}

static size_t header(void) {
    size_t n = format(file, sizeof file, "! XPM2\n%d %d %d 1\n", W, H, COLORS);
    for (int i = 0; i < COLORS; ++i)
        n += format(file+n, sizeof file-n, "%c c #%06x\n", symbols[i], palette[i]);
    return n;
}

static void encode(const struct image *image) {
    size_t n = header();
    for (int y = 0; y < H; ++y) {
        for (int x = 0; x < W; ++x)
            file[n++] = symbols[image->pixels[y*W+x]];
        file[n++] = '\n';
    }
    file[n] = 0;
}

static bool decode(const struct fs_entry *entry, struct image *out) {
    if (entry->directory || strncmp(entry->text, "! XPM2\n", 7)) return false;
    size_t n = header();
    if (entry->size != n + (W+1)*H || memcmp(file, entry->text, n)) return false;
    for (int y = 0; y < H; ++y) {
        for (int x = 0; x < W; ++x) {
            const char *symbol = strchr(symbols, entry->text[n++]);
            if (!symbol || !*symbol) return false;
            if (out) out->pixels[y*W+x] = (uint8_t)(symbol - symbols);
        }
        if (entry->text[n++] != '\n') return false;
    }
    return true;
}

/* A foreign XPM or a plain note with the same first line belongs in Notes.
 * Probing must leave in-progress strokes and unsaved canvases alone. */
bool paint_recognizes(const char *name) {
    const struct fs_entry *entry;
    return name && fs_open(name, &entry) == FS_OK && decode(entry, NULL);
}

static bool read_image(const char *name, bool confirmed, const struct image *expected) {
    const struct fs_entry *entry;
    enum fs_status status = fs_open(name, &entry);
    if (status != FS_OK || entry->directory) {
        notify(fs_error(status == FS_OK ? FS_IS_DIR : status));
        return false;
    }
    /* Preview and discard decisions apply to a specific drawing. Recheck
     * the canonical bytes in case another app replaced it in the meantime. */
    if (expected) {
        encode(expected);
        if (strcmp(file,entry->text)) {
            notify("Drawing changed. Reopen it to review the latest version.");
            return false;
        }
    }
    if (!decode(entry, &pending)) {
        notify("Expected an 80 x 48 Yuti Paint XPM2 drawing");
        return false;
    }
    if (!confirmed && dirty()) {
        mode = DISCARD;
        dialog_start(&modal, entry->path);
        return false;
    }
    saved = history[0] = pending;
    current = back = forward = 0;
    strcpy(path, entry->path);
    return true;
}

bool paint_load(const char *name) {
    finish();
    mode = CANVAS;
    return read_image(name, false, NULL);
}

static void save_as(void) {
    mode = SAVE_AS;
    dialog_start(&modal, *path ? path : "sketch.xpm");
}

static void save(const char *name, bool confirmed) {
    /* Another app can edit the target while Replace is on screen.
     * Keep an independent copy since Search also uses the XPM buffer. */
    static char replace_text[FS_TEXT_MAX + 1];
    const struct fs_entry *entry;
    enum fs_status status = fs_open(name, &entry);
    if (status == FS_OK && entry->directory) status = FS_IS_DIR;
    if (status == FS_OK && entry->read_only) status = FS_READ_ONLY;
    if (confirmed && status == FS_NOT_FOUND) {
        mode = SAVE_AS;
        modal.error = "File moved or removed. Save to create it again.";
        return;
    }
    if (status == FS_OK) {
        if (!confirmed) encode(&saved);
        if ((!confirmed && strcmp(path, entry->path)) ||
            strcmp(confirmed ? replace_text : file, entry->text)) {
            strcpy(replace_text, entry->text);
            mode = REPLACE;
            dialog_start(&modal, entry->path);
            if (confirmed) modal.error = "File changed again. Replace the latest version?";
            return;
        }
    }
    if (status == FS_OK || status == FS_NOT_FOUND) {
        encode(&history[current]);
        status = fs_write(name, file);
    }
    if (status != FS_OK) {
        if (mode != SAVE_AS) save_as();
        modal.error = fs_error(status);
        return;
    }
    fs_open(name, &entry);
    strcpy(path, entry->path);
    saved = history[current];
    mode = CANVAS;
    notify(home_writable() && fs_in_home(path) ?
           "Saved in RAM. Save Home in Settings for the next boot." : "Drawing saved in RAM");
}

static void dialog(struct ui_event e) {
    static const struct { const char *title, *detail, *action; } prompts[] = {
        [OPEN] = {"Open drawing", "Enter an XPM name in Home or an absolute path.", "Open"},
        [SAVE_AS] = {"Save drawing", "Save in Home or enter a path. Adds .xpm to the name.", "Save"},
        [REPLACE] = {"Replace this file?", "Its current contents will be overwritten.", "Replace"},
        [DISCARD] = {"Discard changes and open this drawing?", "Cancel to continue editing.", "Discard"},
        [QUIT] = {"Close without saving?", "Cancel to keep your changes.", "Discard"}
    };
    enum decision result = dialog_event(&modal, e, mode == OPEN || mode == SAVE_AS,
                                         prompts[mode].title, prompts[mode].detail,
                                         prompts[mode].action);
    if (result == WAIT) return;
    if (result == CANCEL) { mode = CANVAS; return; }
    if (mode == QUIT) {
        history[current] = saved;
        close_app(PAINT);
    } else if (mode == DISCARD) {
        mode = CANVAS;
        read_image(modal.value, true, &pending);
    } else if (mode == REPLACE) {
        save(modal.value, true);
    } else {
        char name[FS_PATH_MAX + 1];
        enum fs_status status = app_path(name, FS_HOME, modal.value);
        if (status != FS_OK) { modal.error = fs_error(status); return; }
        size_t n = strlen(name);
        if (n < 4 || strcmp(name+n-4, ".xpm")) {
            if (n+4 > FS_PATH_MAX) { modal.error = fs_error(FS_TOO_LONG); return; }
            strcpy(name+n, ".xpm");
        }
        if (mode == OPEN) paint_load(name);
        else save(name, false);
    }
}

static void select_ink(int i) {
    ink = i;
    if (tool == ERASE) tool = PENCIL;
}

static void command(enum key_code key, bool shift) {
    switch (key) {
    case KEY_O:
        mode = OPEN;
        dialog_start(&modal,*path ? path : "sketch.xpm");
        break;
    case KEY_S:
        if (!*path || shift) save_as();
        else save(path, false);
        break;
    case KEY_Z: if (!shift) { undo(); break; } /* fall through */
    case KEY_Y: redo(); break;
    default: break;
    }
}

static void enter_view(void);

static void keyboard(struct ui_event e) {
    if (e.mods & MOD_CTRL) {
        command(e.key, e.mods & MOD_SHIFT);
        return;
    }
    if (!e.repeat && e.key == KEY_V) enter_view();
    if (e.key == KEY_P) tool = PENCIL;
    if (e.key == KEY_L) tool = STRAIGHT;
    if (e.key == KEY_R) tool = RECTANGLE;
    if (e.key == KEY_E) tool = ERASE;
    if (e.key == KEY_F) tool = FILL;
    if (e.key == KEY_DELETE) clear_canvas();
    if (e.ascii >= '0' && e.ascii <= '9') select_ink(e.ascii-'0');
    if (e.ascii == '[' && radius) radius--;
    if (e.ascii == ']' && radius < 2) radius++;
}

/* Match the pointer's floor mapping with ceil-rounded display boundaries.
 * This keeps strokes aligned even after a non-integer window resize. */
static struct rect fit_image(struct rect b, int zoom) {
    int w = b.w, h = b.h;
    if (w*H > h*W) w = h*W/H;
    else h = w*H/W;
    w *= zoom;
    h *= zoom;
    return (struct rect){b.x+(b.w-w)/2, b.y+(b.h-h)/2, w, h};
}

static int edge(int index, int extent, int cells) {
    return (index*extent + cells-1)/cells;
}

static void draw_image(struct rect r, const struct image *image) {
    fill((struct rect){r.x-1,r.y-1,r.w+2,r.h+2}, BORDER);
    for (int y = 0; y < H; ++y) {
        const uint8_t *row = &image->pixels[y*W];
        int top = edge(y,r.h,H);
        int h = edge(y+1,r.h,H) - top;
        for (int x = 0; x < W;) {
            int end = x+1;
            while (end < W && row[end] == row[x]) ++end;
            int left = edge(x,r.w,W);
            fill((struct rect){r.x+left, r.y+top, edge(end,r.w,W)-left, h}, palette[row[x]]);
            x = end;
        }
    }
}

/* Keep previews independent of the editing history. A preview owns its pixels
 * and canonical path so a change in another app cannot invalidate a borrow. */
static struct {
    struct image image;
    char name[FS_PATH_MAX+1];
    int zoom, x, y, start_x, start_y;
    bool dragging;
} view;

static void reset_view(void) {
    view.zoom = 1;
    view.x = view.y = 0;
    view.dragging = false;
}

static void enter_view(void) {
    view.name[0] = 0;
    reset_view();
    mode = VIEW;
}

static const char *filename(const char *name) {
    const char *base = *name ? name : "Untitled";
    for (; *name; name++) if (*name == '/') base = name+1;
    return base;
}

/* Resolve the folder anew on each navigation. Pick the closest name in
 * byte order, wrapping at either end. Untitled drawings browse Home. */
static void browse(bool next) {
    const char *from = *view.name ? view.name : path;
    char folder[FS_PATH_MAX+1] = FS_HOME;
    if (*from) {
        size_t n = filename(from)-from;
        memcpy(folder, from, n);
        folder[n] = 0;
    }
    const struct fs_entry *dir;
    if (fs_open(folder,&dir) != FS_OK || !dir->directory) {
        notify("Drawing folder unavailable");
        return;
    }
    const struct fs_entry *item, *best = NULL, *wrap = NULL;
    size_t cursor = 0;
    int direction = next ? 1 : -1;
    while ((item = fs_next(dir,&cursor))) {
        if (!decode(item,NULL)) continue;
        if (!wrap || direction*strcmp(item->path,wrap->path) < 0) wrap = item;
        if (direction*strcmp(item->path,from) > 0 &&
            (!best || direction*strcmp(item->path,best->path) < 0))
            best = item;
    }
    if (!best) best = wrap;
    if (!best) {
        notify("No saved Paint drawings in this folder");
        return;
    }
    decode(best,&view.image);
    strcpy(view.name,best->path);
    reset_view();
}

static void zoom(int direction) {
    view.dragging = false;
    if (direction > 0 && view.zoom < 8) {
        view.zoom *= 2;
        view.x *= 2;
        view.y *= 2;
    } else if (direction < 0 && view.zoom > 1) {
        view.zoom /= 2;
        view.x /= 2;
        view.y /= 2;
    }
}

static int limit(int offset, int extent, int available) {
    if (extent <= available) return 0;
    int max = (extent-available)/2, min = max-(extent-available);
    return offset < min ? min : offset > max ? max : offset;
}

static void viewer(struct ui_event e) {
    struct rect b = e.area;
    struct rect panel = {b.x+14,b.y+53,b.w-28,b.h-106};
    struct rect prev = {b.x+14,b.y+11,65,30}, next = {b.x+85,b.y+11,65,30};
    struct rect minus = {b.x+b.w-150,b.y+11,33,30};
    struct rect fit = {b.x+b.w-111,b.y+11,58,30};
    struct rect plus = {b.x+b.w-47,b.y+11,33,30};
    struct rect leave = {b.x+14,b.y+b.h-41,91,30};
    struct rect edit = {b.x+b.w-105,leave.y,91,30};
    bool open = false;
    if (e.action == CLICK) {
        view.dragging = false;
        if (inside(prev,e.x,e.y)) browse(false);
        else if (inside(next,e.x,e.y)) browse(true);
        else if (inside(minus,e.x,e.y)) zoom(-1);
        else if (inside(plus,e.x,e.y)) zoom(1);
        else if (inside(fit,e.x,e.y)) reset_view();
        else if (inside(leave,e.x,e.y)) mode = CANVAS;
        else if (inside(edit,e.x,e.y)) open = true;
        else if (inside(panel,e.x,e.y) && view.zoom > 1) {
            view.dragging = true;
            view.start_x = e.x-view.x;
            view.start_y = e.y-view.y;
        }
    } else if (e.action == DRAG && view.dragging) {
        view.x = e.x-view.start_x;
        view.y = e.y-view.start_y;
    } else if (e.action == RELEASE) view.dragging = false;
    else if (e.action == SCROLL) zoom(e.wheel);
    else if (e.action == KEY && !(e.mods & MOD_CTRL)) {
        if ((!e.repeat && e.key == KEY_V) || e.key == KEY_ESC) mode = CANVAS;
        else if (e.key == KEY_PAGE_UP) browse(false);
        else if (e.key == KEY_PAGE_DOWN) browse(true);
        else if (e.key == KEY_ENTER || e.key == KEY_NUM_ENTER) open = !e.repeat;
        else if (e.ascii == '0') reset_view();
        else if (e.ascii == '+' || e.ascii == '=') zoom(1);
        else if (e.ascii == '-') zoom(-1);
        else if (e.key == KEY_LEFT) view.x += panel.w/8;
        else if (e.key == KEY_RIGHT) view.x -= panel.w/8;
        else if (e.key == KEY_UP) view.y += panel.h/8;
        else if (e.key == KEY_DOWN) view.y -= panel.h/8;
    }
    if (open && *view.name) {
        mode = CANVAS;
        read_image(view.name, false, &view.image);
        return;
    }

    struct rect image = fit_image(panel,view.zoom);
    view.x = limit(view.x,image.w,panel.w);
    view.y = limit(view.y,image.h,panel.h);
    if (e.action != DRAW) return;

    image.x += view.x;
    image.y += view.y;
    struct rect old = clip_to(panel);
    draw_image(image,*view.name ? &view.image : &history[current]);
    restore_clip(old);
    button(prev,"Prev",false);
    button(next,"Next",false);
    if (view.zoom > 1) button(minus,"-",false);
    else label(minus,BODY,DIM,"-");
    button(fit,"Fit",false);
    if (view.zoom < 8) button(plus,"+",false);
    else label(plus,BODY,DIM,"+");
    bool edited = !*view.name && dirty();
    const char *base = filename(*view.name ? view.name : path);
    old = clip_to((struct rect){b.x+164,b.y+11,b.w-328,30});
    text(b.x+164,b.y+19,SMALL,edited ? accent : INK,base);
    restore_clip(old);
    button(leave,"Back",false);
    if (*view.name) button(edit,"Edit file",true);
    text(b.x+122,leave.y+8,SMALL,accent,"Image viewer");
    char hint[48];
    if (view.zoom == 1) strcpy(hint,"PgUp / PgDn to browse");
    else format(hint,sizeof hint,"%dx    Drag or arrows to pan",view.zoom);
    text(b.x+228,leave.y+8,SMALL,MUTED,hint);
}

static void toolbar(struct ui_event e) {
    static const struct { const char *title; enum key_code key; } actions[] = {
        {"Open", KEY_O}, {"Save", KEY_S}, {"Save as", KEY_S}, {"Undo", KEY_Z}, {"Redo", KEY_Y}
    };
    static const char *const tools[] = {"Pencil", "Line", "Fill", "Erase", "Rectangle", "Clear"};
    struct rect b = e.area;
    bool changed = dirty() || drawing;
    int x = b.x + 14;
    for (int i = 0; i < 5; ++i) {
        struct rect r = {x, b.y+11, i == 2 ? 82 : 60, 30};
        bool enabled = (i != 3 || back) && (i != 4 || forward);
        if (e.action == DRAW) {
            if (enabled) button(r, actions[i].title, i == 1 && changed);
            else label(r, BODY, DIM, actions[i].title);
        } else if (enabled && inside(r,e.x,e.y)) {
            command(actions[i].key, i == 2);
            return;
        }
        x += r.w + 6;
    }
    if (e.action == DRAW) {
        const char *base = filename(path);
        if (changed) circle(x+12,b.y+26,3,accent);
        struct rect old = clip_to((struct rect){x+22,b.y,b.x+b.w-36-x,b.h});
        text(x+22,b.y+19,SMALL,MUTED,base);
        restore_clip(old);
        line(b.x,b.y+50,b.x+b.w-1,b.y+50,PANEL);
    }
    int step = b.h < 376 ? 28 : 34;
    for (int i = 0; i <= TOOL_COUNT; ++i) {
        struct rect r = {b.x+14,b.y+56+step*i,84,step-5};
        if (e.action == DRAW) {
            bool active = (int)tool == i;
            if (active || hovered(r)) round_box(r,5,active ? RAISED : PANEL);
            label(r,BODY,active ? accent : INK,tools[i]);
        } else if (inside(r,e.x,e.y)) {
            if (i == TOOL_COUNT) clear_canvas();
            else tool = i;
            return;
        }
    }
    int y = b.y+b.h-70;
    if (e.action == DRAW)
        label((struct rect){b.x+14,y-41,84,21},SMALL,MUTED,"Brush");
    for (int i = 0; i < 3; ++i) {
        struct rect r = {b.x+14+i*29,y-13,26,26};
        if (e.action == DRAW) {
            if (radius == i || hovered(r)) round_box(r,5,RAISED);
            circle(r.x+13,y,2+i*2,radius == i ? accent : INK);
        } else if (inside(r,e.x,e.y)) radius = i;
    }
    for (int i = 0; i < COLORS; ++i) {
        int cx = b.x+28+i*32, cy = b.y+b.h-26;
        struct rect r = {cx-14,cy-14,29,29};
        if (e.action == DRAW) {
            if (ink == i || hovered(r)) circle(cx,cy,14,ink == i ? accent : DIM);
            circle(cx,cy,12,ink == i || hovered(r) ? BG : BORDER);
            circle(cx,cy,10,palette[i]);
        } else if (inside(r,e.x,e.y)) select_ink(i);
    }
    struct rect view_button = {b.x+b.w-90,b.y+b.h-41,76,30};
    if (e.action == DRAW) {
        int y = b.y+b.h-32;
        if (b.w >= 646) text(b.x+375,y,SMALL,MUTED,"Ctrl+click to pick");
        text(b.x+b.w-153,y,SMALL,MUTED,"80 x 48");
        button(view_button, "View", false);
    } else if (inside(view_button,e.x,e.y)) enter_view();
}

static int cell(int position, int extent, int count) {
    /* Clamp shape endpoints. Freehand strokes keep the real pointer path
     * outside the paper, rounding negative coordinates down too. */
    if (tool == STRAIGHT || tool == RECTANGLE) {
        if (position < 0) return 0;
        if (position >= extent) return count-1;
    }
    if (position < 0) return (position*count - extent + 1)/extent;
    return position*count/extent;
}

bool paint_ui(struct ui_event e) {
    if (e.action == CLICK || e.action == KEY || e.action == CLOSE) finish();
    if (e.action == CLOSE) {
        if (dirty()) {
            mode = QUIT;
            dialog_start(&modal, *path ? path : "Untitled");
            return false;
        }
        mode = CANVAS;
        current = back = forward = 0;
        memset(&saved, 0, sizeof saved);
        history[0] = saved;
        path[0] = 0;
        return true;
    }
    if (mode == VIEW) {
        viewer(e);
        return true;
    }
    struct rect b = e.area;
    struct rect canvas = fit_image((struct rect){b.x+112,b.y+54,b.w-126,b.h-108},1);
    if (e.action == DRAW) {
        toolbar(e);
        draw_image(canvas,drawing ? &pending : &history[current]);
    }
    if (mode != CANVAS) {
        dialog(e);
        return true;
    }
    if (e.action == KEY) keyboard(e);
    if (e.action == CLICK) {
        if (!inside(canvas,e.x,e.y)) {
            toolbar(e);
            return true;
        }
        last_x = cell(e.x-canvas.x,canvas.w,W);
        last_y = cell(e.y-canvas.y,canvas.h,H);
        if (e.mods & MOD_CTRL) {
            select_ink(history[current].pixels[last_y*W+last_x]);
            return true;
        }
        pending = history[current];
        drawing = true;
        if (tool == FILL) {
            bucket(last_y*W+last_x);
            finish();
        } else stamp(last_x,last_y);
    }
    if (drawing && (e.action == DRAG || e.action == RELEASE)) {
        stroke(cell(e.x-canvas.x,canvas.w,W), cell(e.y-canvas.y,canvas.h,H));
        if (e.action == RELEASE) finish();
    }
    return true;
}
