#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <yuti/fs.h>
#include <yuti/graphics.h>
#include <yuti/home.h>

/* Exercise the event API and real RAM files. Capture the pixel under a
 * chosen point independently of the guest display and window manager. */
static struct rect area = {0,0,650,415};
static int probe_x, probe_y;
static uint32_t color;
static bool closed;
uint32_t accent = 0xffb36b;

bool home_writable(void) { return false; }
void notify(const char *s) { assert(s && *s); }
void close_app(enum app app) {
    assert(app == PAINT);
    closed = paint_ui((struct ui_event){.action=CLOSE});
}

bool inside(struct rect b, int x, int y) {
    return x >= b.x && x < b.x+b.w && y >= b.y && y < b.y+b.h;
}
bool hovered(struct rect b) { (void)b; return false; }
struct rect clip_to(struct rect b) { return b; }
void restore_clip(struct rect b) { (void)b; }
void fill(struct rect b, uint32_t rgb) { if (inside(b,probe_x,probe_y)) color = rgb; }
void round_box(struct rect b, int r, uint32_t rgb) { (void)r; fill(b,rgb); }
void circle(int x, int y, int r, uint32_t c) { fill((struct rect){x,y,r,r},c); }
void line(int x, int y, int x2, int y2, uint32_t c) { fill((struct rect){x,y,x2-x,y2-y},c); }
void shade(struct rect b, uint32_t c, unsigned a) { (void)a; fill(b,c); }
void text(int x, int y, enum font f, uint32_t c, const char *s) {
    (void)x; (void)y; (void)f; (void)c; assert(s);
}
void label(struct rect b, enum font f, uint32_t c, const char *s) { text(b.x,b.y,f,c,s); }
void button(struct rect b, const char *s, bool hot) { label(b, BODY, hot ? accent : BG, s); }

static uint32_t pixel(int x, int y) {
    probe_x = x;
    probe_y = y;
    color = 0;
    assert(paint_ui((struct ui_event){.action=DRAW,.area=area}));
    return color;
}

static void point(enum action a, int x, int y) {
    assert(paint_ui((struct ui_event){.action=a,.area=area,.x=x,.y=y}));
}

static void click(int x, int y) {
    point(CLICK,x,y);
    point(RELEASE,x,y);
}

static void key(enum key_code key, unsigned mods) {
    assert(paint_ui((struct ui_event){.action=KEY,.area=area,.key=key,.mods=mods}));
}

static void type(const char *s) {
    while (*s) assert(paint_ui((struct ui_event){.action=KEY,.area=area,.ascii=*s++}));
}

enum { PAPER = 0xfff7e9, INK_COLOR = 0x24212a, ORANGE = 0xe87842 };

static void gestures(void) {
    assert(pixel(280,200) == PAPER);
    point(CLICK,140,200);
    point(DRAG,400,200);
    point(RELEASE,585,200);
    assert(pixel(280,200) == INK_COLOR && pixel(580,200) == INK_COLOR);
    key(KEY_Z, MOD_CTRL);
    assert(pixel(280,200) == PAPER && pixel(580,200) == PAPER);
    key(KEY_Y, MOD_CTRL);
    assert(pixel(280,200) == INK_COLOR);
    key(KEY_E, 0);
    click(280,200);
    assert(pixel(280,200) == PAPER && pixel(268,200) == INK_COLOR);
    key(KEY_DELETE, 0);
    click(156,389); /* fourth ink swatch */
    click(49,101); /* straight line */
    point(CLICK,118,54);
    point(DRAG,118,350);
    assert(pixel(119,220) == ORANGE);
    point(RELEASE,800,54);
    assert(pixel(119,220) == PAPER && pixel(628,54) == ORANGE);
    key(KEY_F, 0);
    type("1");
    click(150,254);
    assert(pixel(220,60) == ORANGE);
    assert(pixel(626,360) == INK_COLOR && pixel(120,56) == ORANGE);
    key(KEY_DELETE, 0);
    click(275,200); /* all 3840 pixels in one flood */
    assert(pixel(118,54) == INK_COLOR && pixel(628,360) == INK_COLOR);
    key(KEY_DELETE, 0);
    key(KEY_P, 0);
    click(85,345); /* large brush clipped at the border */
    click(118,54);
    assert(pixel(120,67) == INK_COLOR && pixel(142,54) == PAPER);
}

static void files(void) {
    const struct fs_entry *entry;
    key(KEY_S, MOD_CTRL);
    key(KEY_ENTER, 0);
    assert(fs_open("sketch.xpm",&entry) == FS_OK);
    assert(entry->size == 4038 && !strncmp(entry->text,"! XPM2\n80 48 11 1\n",18));
    char good[FS_TEXT_MAX+1];
    strcpy(good,entry->text);
    assert(paint_ui((struct ui_event){.action=CLOSE}));
    assert(pixel(120,67) == PAPER);
    key(KEY_O, MOD_CTRL);
    key(KEY_ENTER, 0);
    assert(pixel(120,67) == INK_COLOR);

    /* The saved copy must survive invalid reads and abandoned replacements. */
    assert(fs_write("bad.xpm", "not an image") == FS_OK);
    assert(!paint_load("bad.xpm"));
    assert(!paint_recognizes(NULL) && !paint_recognizes("bad.xpm"));
    assert(paint_recognizes("sketch.xpm"));
    good[150] = '?';
    assert(fs_write("bad.xpm",good) == FS_OK);
    assert(!paint_recognizes("bad.xpm"));
    assert(!paint_load("bad.xpm"));
    assert(pixel(120,67) == INK_COLOR);
    key(KEY_DELETE,0);
    assert(!paint_load("sketch.xpm"));
    key(KEY_ESC,0);
    assert(pixel(120,67) == PAPER);
    assert(!paint_ui((struct ui_event){.action=CLOSE}));
    key(KEY_ESC,0);
    assert(fs_write("sketch.xpm", "external edit") == FS_OK);
    key(KEY_S, MOD_CTRL);
    key(KEY_ESC,0);
    assert(fs_open("sketch.xpm",&entry) == FS_OK && !strcmp(entry->text,"external edit"));
    key(KEY_S, MOD_CTRL | MOD_SHIFT);
    type("new");
    key(KEY_ENTER,0);
    assert(fs_open("new.xpm",&entry) == FS_OK);
    assert(!paint_load("missing.xpm"));
    area = (struct rect){20,30,530,340};
    click(230,242);
    assert(pixel(230,242) == INK_COLOR);
    assert(!paint_ui((struct ui_event){.action=CLOSE}));
    key(KEY_ENTER,0);
    assert(closed && pixel(230,242) == PAPER);
}

int main(void) {
    fs_init();
    gestures();
    files();
    puts("PASS Paint gestures, fill, history, XPM2, conflicts and dirty close");
}
