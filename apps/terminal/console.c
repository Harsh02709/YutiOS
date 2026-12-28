#include <string.h>
#include <yuti/calc.h>
#include <yuti/clipboard.h>
#include <yuti/graphics.h>
#include <yuti/log.h>
#include <yuti/memory.h>
#include <yuti/terminal.h>
#include <yuti/home.h>
#include <yuti/fs.h>
#include <yuti/user.h>

_Static_assert(FS_TEXT_MAX <= USER_INPUT_MAX, "user file input limit");

enum { LINES = 256, COLS = 160 };
static char scrollback[LINES][COLS+1], command[TERMINAL_LINE_MAX+1], draft[sizeof command];
static int row, column, available, scroll, pos, age = -1;
static bool started;

void terminal_output(const char *s) {
    while (*s) {
        if (*s == '\n' || column == COLS) {
            row = (row+1)%LINES;
            if (available < LINES-1) available++;
            column = 0;
            scrollback[row][0] = 0;
        }
        if (*s != '\n') {
            scrollback[row][column++] = *s;
            scrollback[row][column] = 0;
        }
        ++s;
    }
}

static void print(const char *fmt, ...) {
    char buffer[256];
    va_list args;
    va_start(args,fmt);
    vformat(buffer,sizeof buffer,fmt,args);
    va_end(args);
    terminal_output(buffer);
    terminal_output("\n");
}

bool terminal_system(const char *cmd, const char *args) {
    char cpu[49], result[64];
    struct memory_stats m = memory_stats();
    struct rtc_time t;
    cpu_brand(cpu);
    if (!strcmp(cmd,"clear")) {
        row = column = available = scroll = 0;
        scrollback[0][0] = 0;
    } else if (!strcmp(cmd,"about") || !strcmp(cmd,"version"))
        print("Yuti OS 0.1   x86-64   /   made by Harsh");
    else if (!strcmp(cmd,"sysinfo")) {
        print("Yuti OS 0.1   /   %s   /   %d x %d",cpu,width,height);
        print("%zu KiB free   /   uptime %lu s",m.free_pages*4,ticks()/TICKS_PER_SECOND);
        print("IRQs: timer %lu, keyboard %lu, mouse %lu",irq_count(0),irq_count(1),irq_count(12));
    } else if (!strcmp(cmd,"memory")) {
        print("%zu / %zu KiB free; heap %zu bytes",m.free_pages*4,m.total_pages*4,m.heap_bytes);
    } else if (!strcmp(cmd,"cpu")) print("%s",cpu);
    else if (!strcmp(cmd,"uptime")) print("%lu seconds",ticks()/TICKS_PER_SECOND);
    else if (!strcmp(cmd,"run"))
        print("%s", !strcmp(args,"hello") ? user_hello() :
                    !strcmp(args,"duet") ? user_duet() :
                    "Use run hello, run duet, wc path or letters path");
    else if (!strcmp(cmd,"wc") || !strcmp(cmd,"letters")) {
        const struct fs_entry *file;
        enum fs_status status = fs_open(args,&file);
        if (status == FS_OK && file->directory) status = FS_IS_DIR;
        if (status != FS_OK) print("%s: %s",cmd,fs_error(status));
        else if (!strcmp(cmd,"letters")) print("%s",user_letters(file->text,file->size));
        else print("%s",user_wc(file->text,file->size));
    } else if (!strcmp(cmd,"calc")) {
        bool ok = calc_eval(args,result);
        print("%s%s",ok ? "= " : "Error: ",result);
    } else if (!strcmp(cmd,"reboot")) reboot();
    else if (!strcmp(cmd,"shutdown")) shutdown();
    else if (!strcmp(cmd,"date") && rtc_read(&t)) print("%u-%02u-%02u",t.year,t.month,t.day);
    else if (!strcmp(cmd,"time") && rtc_read(&t)) print("%02u:%02u:%02u",t.hour,t.minute,t.second);
    else return false;
    return true;
}

static void edit(struct ui_event e) {
    int len = strlen(command);
    scroll = 0;
    if (e.key == KEY_ENTER || e.key == KEY_NUM_ENTER) {
        terminal_output("> ");
        terminal_output(command);
        terminal_output("\n");
        terminal_execute(command);
        if (column) terminal_output("\n");
        klog("DEBUG","terminal command complete");
        age = -1;
        pos = 0;
        command[0] = 0;
    } else if (e.key == KEY_UP || e.key == KEY_DOWN) {
        if (age < 0) strcpy(draft,command);
        int next = age + (e.key == KEY_UP ? 1 : -1);
        const char *s = next < 0 ? draft : terminal_history(next);
        if (s && next >= -1) {
            age = next;
            strcpy(command,s);
            pos = strlen(s);
        }
    } else if (e.key == KEY_LEFT && pos) --pos;
    else if (e.key == KEY_RIGHT && pos < len) ++pos;
    else if (e.key == KEY_HOME) pos = 0;
    else if (e.key == KEY_END) pos = len;
    else if (e.key == KEY_TAB) {
        const char *s = terminal_complete(command);
        if (s) {
            strcpy(command,s);
            pos = strlen(s);
        }
    } else if (e.key == KEY_BACKSPACE && pos) {
        --pos;
        memmove(command+pos,command+pos+1,len-pos);
    } else if (e.key == KEY_DELETE && pos < len) {
        memmove(command+pos,command+pos+1,len-pos);
    } else if (e.mods & MOD_CTRL) {
        if (e.key == KEY_L) terminal_system("clear","");
        else if ((e.mods & MOD_SHIFT) && e.key == KEY_C) {
            notify(clipboard_copy(command, len) ? "Command copied" : "No command to copy");
        } else if ((e.mods & MOD_SHIFT) && e.key == KEY_V) {
            const char *error = clipboard_paste_line(command, sizeof command, pos);
            if (error) notify(error);
            else pos += strlen(clipboard_text());
        } else if (e.key == KEY_C) { pos = 0; command[0] = 0; age = -1; }
    } else if (e.ascii >= ' ' && e.ascii <= '~' && len < TERMINAL_LINE_MAX) {
        memmove(command+pos+1,command+pos,len-pos+1);
        command[pos++] = e.ascii;
    }
}

bool terminal_ui(struct ui_event e) {
    if (!started) {
        print("Yuti OS 0.1   /   Type help to list commands.");
        print("%s",home_message());
        if (home_writable())
            print("Run snapshot to keep Home files across reboots.");
        terminal_output("\n");
        started = true;
    }
    if (e.action == KEY && e.key == KEY_PAGE_UP) scroll += 8;
    else if (e.action == KEY && e.key == KEY_PAGE_DOWN) scroll -= 8;
    else if (e.action == KEY) edit(e);
    else if (e.action == SCROLL) scroll += e.wheel*3;
    if (scroll < 0) scroll = 0;
    if (scroll > available) scroll = available;
    if (e.action != DRAW) return true;

    struct rect b = e.area;
    int cols = (b.w-42)/9;
    int x = b.x+20, y = b.y+b.h-37;
    text(x,b.y+14,SMALL,accent,terminal_cwd());
    line(x,b.y+40,b.x+b.w-20,b.y+40,BORDER);
    text(x,y,MONO,accent,">");
    int start = pos >= cols-2 ? pos-cols+3 : 0;
    text(x+18,y,MONO,INK,command+start);
    fill((struct rect){x+18+(pos-start)*9,y-1,2,18},accent);
    for (int i = scroll+1; i <= available && y >= b.y+70; ++i) {
        const char *s = scrollback[(row+LINES-i)%LINES];
        int n = strlen(s);
        for (int j = (n ? (n-1)/cols : 0); j >= 0 && y >= b.y+70; j--) {
            char chunk[COLS+1];
            int len = n-j*cols < cols ? n-j*cols : cols;
            memcpy(chunk,s+j*cols,len);
            chunk[len] = 0;
            y -= 20;
            text(x,y,MONO,*s == '>' ? accent : INK,chunk);
        }
    }
    return true;
}
