#include "preview.h"
#include <string.h>
#include <yuti/clipboard.h>
#include <yuti/fs.h>
#include <yuti/graphics.h>
#include <yuti/log.h>

static char query[96];
static int selected;
static unsigned scope, file_type;
static const char *const types[] = {"", "type:text ", "type:paint "};
static const char *const filters[] = {"", "in:home ", "in:docs "};

static void scopes(struct ui_event e) {
    static const char *const names[] = {"All", "Home", "Guides"};
    for (unsigned i = 0; i < 3; ++i) {
        struct rect tab = {e.area.x+22+(int)i*73, e.area.y+79, 70, 28};
        if (e.action == CLICK && inside(tab,e.x,e.y)) {
            scope = i;
            selected = 0;
        }
        if (e.action != DRAW) continue;
        if (scope == i || hovered(tab))
            round_box(tab,6,scope == i ? RAISED : PANEL);
        label(tab,SMALL,scope == i ? accent : MUTED,names[i]);
    }
    static const char *const labels[] = {"Any file", "Text", "Paint"};
    struct rect type = {e.area.x+244,e.area.y+79,82,28};
    if ((e.action == CLICK && inside(type,e.x,e.y)) ||
        (e.action == KEY && e.key == KEY_F3)) {
        file_type = (file_type + ((e.mods & MOD_SHIFT) ? 2 : 1)) % 3;
        selected = 0;
    }
    if (e.action == DRAW) button(type,labels[file_type],file_type != 0);
}

static void snippet(struct rect r, struct fs_match hit) {
    char s[120];
    size_t start = hit.length && hit.offset > 24 ? hit.offset-24 : 0;
    size_t n = hit.file->size-start;
    if (n >= sizeof s) n = sizeof s - 1;
    for (size_t i=0; i<n; i++) {
        char c = hit.file->text[start+i];
        s[i] = c < ' ' ? ' ' : c;
    }
    s[n] = 0;
    int width = measure(SMALL,s);
    bool clipped = start+n < hit.file->size || width > r.w;
    if (clipped) {
        int limit = r.w - measure(SMALL,"...");
        while (n && width > limit) {
            width -= measure(SMALL,s+n-1);
            s[--n] = 0;
        }
        text(r.x+width,r.y,SMALL,MUTED,"...");
    }
    struct rect old = clip_to(r);
    text(r.x,r.y,SMALL,MUTED,s);
    if (hit.length && hit.offset-start < n) {
        size_t a = hit.offset-start;
        char first = s[a];
        s[a] = 0;
        int x = r.x + measure(SMALL,s);
        s[a] = first;
        if (a + hit.length < n) s[a+hit.length] = 0;
        text(x,r.y,SMALL,accent,s+a);
    }
    restore_clip(old);
}

bool search_ui(struct ui_event e) {
    struct rect b = e.area;
    struct rect field = {b.x+22,b.y+19,b.w-44,52};
    struct rect clear = {field.x+field.w-69,field.y+9,59,34};
    if (e.action == KEY && e.repeat && (e.key == KEY_ESC || e.key == KEY_F2 ||
        e.key == KEY_ENTER || e.key == KEY_NUM_ENTER || e.key == KEY_F3)) return true;
    if (e.action == CLOSE || (!preview_active() && e.action == CLICK && inside(clear,e.x,e.y))) {
        preview_close();
        query[0] = 0;
        selected = scope = file_type = 0;
        return true;
    }
    if (!preview_active() && e.action == KEY) {
        size_t n = strlen(query);
        if (e.key == KEY_TAB) {
            scope = (scope + ((e.mods & MOD_SHIFT) ? 2 : 1)) % 3;
            selected = 0;
        } else if (e.key == KEY_V && (e.mods & MOD_CTRL)) {
            const char *error = clipboard_paste_line(query, sizeof query, n);
            if (error) {
                notify(error);
                return true;
            }
            selected = 0;
        } else if (e.key == KEY_ESC || (e.key == KEY_L && (e.mods & MOD_CTRL))) {
            if (!n && !scope && !file_type && e.key == KEY_ESC) close_app(SEARCH);
            selected = scope = file_type = 0;
            query[0] = 0;
        } else if (e.key == KEY_BACKSPACE && n) query[--n] = 0;
        else if (e.ascii >= ' ' && e.ascii <= '~' && n+1 < sizeof query) {
            query[n] = e.ascii;
            query[n+1] = 0;
        } else if (e.key == KEY_DOWN) selected++;
        else if (e.key == KEY_UP) selected--;
        if (e.key == KEY_BACKSPACE || e.ascii >= ' ') selected = 0;
    }
    if (!preview_active()) scopes(e);
    struct fs_match hits[FS_MAX_ENTRIES];
    char terms[sizeof query + sizeof "in:home type:paint "];
    format(terms,sizeof terms,"%s%s%s",filters[scope],types[file_type],query);
    int count = fs_search(terms, hits, FS_MAX_ENTRIES);
    if (preview_active() && preview_event(e,hits,count,&selected)) return true;
    if (e.action == SCROLL) selected -= e.wheel;
    if (selected >= count) selected = count - 1;
    if (selected < 0) selected = 0;
    if (e.action == KEY && e.key == KEY_F2 && count) {
        preview_begin(hits+selected);
        return true;
    }
    if (e.action == KEY && (e.key == KEY_ENTER || e.key == KEY_NUM_ENTER) && count) {
        open_document(hits[selected].file->path);
        return true;
    }
    if (e.action == DRAW) {
        round_box(field,10,RAISED);
        icon(SEARCH,field.x+12,field.y+10,accent);
        int x = field.x+55;
        const char *visible = query;
        while (measure(BODY,visible) > field.w-140) ++visible;
        text(x,field.y+18,BODY,*query ? INK : MUTED,*query ? visible : "Search documents and guides");
        fill((struct rect){x+measure(BODY,visible)-2,field.y+17,2,18}, accent);
        if (*terms) button(clear,"Clear",false);
        char status[60];
        format(status,sizeof status,"%d result%s",count,count == 1 ? "" : "s");
        if (*terms) text(b.x+b.w-115-measure(SMALL,status),b.y+86,SMALL,MUTED,status);
        circle(b.x+b.w-82,b.y+93,3,accent);
        text(b.x+b.w-72,b.y+86,SMALL,MUTED,"Offline");
        if (!count) {
            label((struct rect){b.x,b.y+b.h/2-6,b.w,40}, LARGE, INK,
                  *terms ? "No matches" : "Find a note, file or topic");
            label((struct rect){b.x,b.y+b.h/2+38,b.w,30},BODY,MUTED,
                  *terms ? "Try a shorter word or change the filter." :
                           "Use quotes for exact phrases like \"keyboard interrupts\".");
        }
        text(b.x+26,b.y+b.h-28,SMALL,DIM,"Tab   Place     F3   Type     F2   Preview     Enter   Open     Esc   Clear");
    }
    int rows = (b.h-153)/62;
    int first = selected >= rows ? selected-rows+1 : 0;
    for (int i = first; i < count && i < first+rows; ++i) {
        struct rect r = {b.x+18,b.y+117+(i-first)*62,b.w-36,59};
        struct rect peek = {r.x+r.w-99,r.y+13,88,33};
        if (e.action == CLICK && inside(r,e.x,e.y)) {
            selected = i;
            if (inside(peek,e.x,e.y)) preview_begin(hits+i);
            else open_document(hits[i].file->path);
            break;
        }
        if (e.action != DRAW) continue;
        if (i == selected || hovered(r)) round_box(r,7,i == selected ? RAISED : PANEL);
        if (i == selected || hovered(r)) button(peek,"Preview",false);
        r.w -= 100;
        bool drawing = hits[i].file->drawing;
        icon(drawing ? PAINT : NOTES,r.x+10,r.y+13,i == selected ? accent : MUTED);
        struct rect old = clip_to((struct rect){r.x+52,r.y,r.w-64,r.h});
        const char *path = hits[i].file->path;
        int left = r.x+52;
        if (measure(BOLD,path) > r.w-64) {
            text(left,r.y+9,BOLD,MUTED,"...");
            left += measure(BOLD,"...");
            while (*path && measure(BOLD,path) > r.x+r.w-12-left)
                ++path;
        }
        text(left,r.y+9,BOLD,INK,path);
        if (drawing) text(r.x+52,r.y+33,SMALL,MUTED,"Paint drawing    80 x 48    XPM2");
        else snippet((struct rect){r.x+52,r.y+33,r.w-64,20},hits[i]);
        restore_clip(old);
    }
    return true;
}
