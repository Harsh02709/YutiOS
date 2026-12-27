#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <yuti/fs.h>
#include <yuti/graphics.h>

/* Dispatch UI events without the window manager. Rendering is exercised in
 * QEMU; these tests observe the actual files, index and lifecycle decisions. */
static struct rect area = {27, 60, 530, 340};
static bool (*ui)(struct ui_event) = files_ui;
static unsigned closed;
uint32_t accent = 0xffaf43;

void open_document(const char *path)
{
    assert(notes_load(path));
    ui = notes_ui;
}

void close_app(enum app app)
{
    assert(app == NOTES);
    assert(notes_ui((struct ui_event){.action = CLOSE, .area = area}));
    ++closed;
}

void open_storage(void) { assert(false); }
void notify(const char *s) { assert(s); }
bool inside(struct rect r, int x, int y)
{
    return x >= r.x && x < r.x + r.w && y >= r.y && y < r.y + r.h;
}
bool hovered(struct rect r) { (void)r; return false; }
struct rect clip_to(struct rect r) { return r; }
void restore_clip(struct rect r) { (void)r; }
void fill(struct rect r, uint32_t rgb) { (void)r; (void)rgb; }
void shade(struct rect r, uint32_t rgb, unsigned alpha) { assert(alpha < 256); fill(r, rgb); }
void round_box(struct rect r, int radius, uint32_t rgb) { (void)radius; fill(r, rgb); }
void line(int x, int y, int x2, int y2, uint32_t rgb)
{
    (void)x; (void)y; (void)x2; (void)y2; (void)rgb;
}
void circle(int x, int y, int radius, uint32_t rgb) { line(x, y, radius, radius, rgb); }
int measure(enum font font, const char *s) { (void)font; return 9 * (int)strlen(s); }
void text(int x, int y, enum font font, uint32_t rgb, const char *s)
{
    (void)x; (void)y; (void)font; (void)rgb; assert(s);
}
void label(struct rect r, enum font font, uint32_t rgb, const char *s)
{
    text(r.x, r.y, font, rgb, s);
}
void button(struct rect r, const char *s, bool primary) { (void)primary; label(r, BODY, INK, s); }

static void event(struct ui_event e)
{
    e.area = area;
    assert(ui(e));
    assert(ui((struct ui_event){.action = DRAW, .area = area}));
}

static void key(enum key_code code, unsigned mods)
{
    event((struct ui_event){.action = KEY, .key = code, .mods = mods});
}

static void type(const char *s)
{
    while (*s)
        event((struct ui_event){.action = KEY, .ascii = *s++});
}

static void enter(const char *s)
{
    type(s);
    key(KEY_ENTER, 0);
}

static void expect(const char *path, const char *value)
{
    const struct fs_entry *entry;
    if (!value) {
        assert(fs_open(path, &entry) == FS_NOT_FOUND);
        return;
    }
    assert(fs_open(path, &entry) == FS_OK && !entry->directory);
    assert(strcmp(entry->text, value) == 0);
}

static void workflow(void)
{
    key(KEY_N, MOD_CTRL | MOD_SHIFT);
    enter("draft");
    key(KEY_ENTER, 0);
    key(KEY_N, MOD_CTRL);
    enter("note");
    assert(ui == notes_ui);
    enter("first");
    type("unique33");
    key(KEY_S, MOD_CTRL);
    expect("draft/note", "first\nunique33");
    struct fs_match match;
    assert(fs_search("unique33", &match, 1) == 1);
    assert(strcmp(match.file->path, FS_HOME "/draft/note") == 0);

    key(KEY_F, MOD_CTRL);
    enter("first");
    type("A");
    key(KEY_Z, MOD_CTRL);
    key(KEY_Y, MOD_CTRL);
    key(KEY_A, MOD_CTRL);
    key(KEY_C, MOD_CTRL);
    key(KEY_END, MOD_CTRL);
    key(KEY_V, MOD_CTRL);
    key(KEY_S, MOD_CTRL | MOD_SHIFT);
    enter("copy");
    expect("copy", "A\nunique33A\nunique33");
    expect("draft/note", "first\nunique33");

    ui = files_ui;
    key(KEY_F2, 0);
    enter("final");
    expect("draft/note", NULL);
    expect("draft/final", "first\nunique33");
    key(KEY_X, MOD_CTRL);
    key(KEY_BACKSPACE, 0);
    key(KEY_V, MOD_CTRL);
    key(KEY_ENTER, 0);
    expect("draft/final", NULL);
    expect("final", "first\nunique33");
    key(KEY_DELETE, 0);
    key(KEY_ESC, 0);
    expect("final", "first\nunique33");
    key(KEY_DELETE, 0);
    key(KEY_ENTER, 0);
    expect("final", NULL);
}

static void protect_edits(void)
{
    ui = notes_ui;
    assert(notes_load("copy"));
    type("!");
    assert(!notes_load("/docs/start.txt"));
    key(KEY_ESC, 0);
    assert(fs_write("copy", "external") == FS_OK);
    key(KEY_S, MOD_CTRL);
    key(KEY_ESC, 0);
    expect("copy", "external");
    key(KEY_S, MOD_CTRL);
    key(KEY_ENTER, 0);
    expect("copy", "!A\nunique33A\nunique33");

    event((struct ui_event){.action = CLICK, .x = area.x + 68, .y = area.y + 63});
    event((struct ui_event){.action = DRAG, .x = area.x + 86, .y = area.y + 63});
    event((struct ui_event){.action = RELEASE});
    key(KEY_BACKSPACE, 0);
    assert(!notes_ui((struct ui_event){.action = CLOSE, .area = area}));
    key(KEY_ESC, 0);
    key(KEY_S, MOD_CTRL);
    expect("copy", "\nunique33A\nunique33");
    type("unsaved");
    assert(!notes_ui((struct ui_event){.action = CLOSE, .area = area}));
    key(KEY_ENTER, 0);
    assert(closed == 1);
    expect("copy", "\nunique33A\nunique33");
}

static void limits(void)
{
    char lines[FS_TEXT_MAX + 1];
    memset(lines, '\n', FS_TEXT_MAX);
    lines[FS_TEXT_MAX] = '\0';
    assert(fs_write("full", lines) == FS_OK);
    assert(notes_load("full"));
    key(KEY_END, MOD_CTRL);
    type("x");
    key(KEY_S, MOD_CTRL);
    expect("full", lines);
    key(KEY_A, MOD_CTRL);
    type("abcdefghijklmnopqrstuvwxyz");
    key(KEY_S, MOD_CTRL);
    expect("full", "abcdefghijklmnopqrstuvwxyz");
    key(KEY_N, MOD_CTRL);
    type("draft");
    assert(!notes_load("missing"));
    key(KEY_ENTER, 0);
    key(KEY_S, MOD_CTRL);
    enter("survived");
    expect("survived", "draft");
}

int main(void)
{
    fs_init();
    workflow();
    protect_edits();
    limits();
    puts("PASS Files and Notes event handling, search, edits and conflict prompts");
    return 0;
}
