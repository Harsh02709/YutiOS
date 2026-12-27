#include <string.h>
#include <yuti/clipboard.h>
#include <yuti/fs.h>
#include <yuti/graphics.h>
#include <yuti/log.h>

static char query[96];
static int selected;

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
    struct rect old = clip_to(r);
    text(r.x,r.y,SMALL,MUTED,s);
    if (hit.length) {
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
    if (e.action == CLOSE || (e.action == CLICK && inside(clear,e.x,e.y))) {
        query[0] = 0;
        selected = 0;
        return true;
    }
    if (e.action == KEY) {
        size_t n = strlen(query);
        if (e.key == KEY_V && (e.mods & MOD_CTRL)) {
            const char *error = clipboard_paste_line(query, sizeof query, n);
            if (error) {
                notify(error);
                return true;
            }
            selected = 0;
        } else if (e.key == KEY_ESC || (e.key == KEY_L && (e.mods & MOD_CTRL))) {
            if (!n && e.key == KEY_ESC) close_app(SEARCH);
            query[0] = 0;
        } else if (e.key == KEY_BACKSPACE && n) query[--n] = 0;
        else if (e.ascii >= ' ' && e.ascii <= '~' && n+1 < sizeof query) {
            query[n] = e.ascii;
            query[n+1] = 0;
        } else if (e.key == KEY_DOWN) selected++;
        else if (e.key == KEY_UP) selected--;
        if (e.key == KEY_BACKSPACE || e.ascii >= ' ') selected = 0;
    }
    struct fs_match hits[FS_MAX_ENTRIES];
    int count = fs_search(query, hits, FS_MAX_ENTRIES);
    if (e.action == SCROLL) selected -= e.wheel;
    if (selected >= count) selected = count - 1;
    if (selected < 0) selected = 0;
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
        if (*query) button(clear,"Clear",false);
        char status[60];
        format(status,sizeof status,"%d local result%s",count,count == 1 ? "" : "s");
        text(b.x+26,b.y+88,SMALL,MUTED,*query ? status : "On this device");
        text(b.x+b.w-73,b.y+88,SMALL,accent,"Offline");
        if (!count) {
            label((struct rect){b.x,b.y+b.h/2-6,b.w,40}, LARGE, INK,
                  *query ? "No matches" : "Find a note, file or topic");
            label((struct rect){b.x,b.y+b.h/2+38,b.w,30},BODY,MUTED,
                  *query ? "Try a shorter word or check your spelling." :
                           "Try keyboard, memory or algorithms.");
        }
        text(b.x+26,b.y+b.h-28,SMALL,DIM,"Up / Down    Select        Enter    Open in Notes        Esc    Clear or close");
    }
    int rows = (b.h-147)/62;
    int first = selected >= rows ? selected-rows+1 : 0;
    for (int i = first; i < count && i < first+rows; ++i) {
        struct rect r = {b.x+18,b.y+111+(i-first)*62,b.w-36,59};
        if (e.action == CLICK && inside(r,e.x,e.y)) {
            selected = i;
            open_document(hits[i].file->path);
            break;
        }
        if (e.action != DRAW) continue;
        if (i == selected || hovered(r)) round_box(r,7,i == selected ? RAISED : PANEL);
        icon(NOTES,r.x+10,r.y+13,i == selected ? accent : MUTED);
        struct rect old = clip_to((struct rect){r.x+52,r.y,r.w-64,r.h});
        text(r.x+52,r.y+9,BOLD,INK,hits[i].file->path);
        snippet((struct rect){r.x+52,r.y+33,r.w-64,20},hits[i]);
        restore_clip(old);
    }
    return true;
}
