#include "desktop/shell.h"
#include <yuti/fs.h>
#include <yuti/memory.h>
#include <yuti/log.h>

bool system_ui(struct ui_event e) {
    if (e.action != DRAW) return true;
    struct rect b = e.area;
    int x = b.x + 26, y = b.y + 22;
    text(x,y,LARGE,INK,"Yuti OS 0.1");
    text(x,y+36,BODY,MUTED,"x86-64   /   Monolithic kernel   /   Single CPU");
    static const char *labels[] = {
        "CPU", "Uptime", "Display", "Free memory", "Heap in use", "RAM volume",
        "Timer IRQs", "Keyboard / mouse", "Dropped events", "Open applications"
    };
    char info[10][80];
    struct memory_stats m = memory_stats();
    int count = 0;
    for (int i=0; i<APP_COUNT; i++) count += windows[i].open;
    cpu_brand(info[0]);
    format(info[1],80,"%lu seconds",ticks()/TICKS_PER_SECOND);
    format(info[2],80,"%d x %d   RGB32",width,height);
    format(info[3],80,"%zu / %zu KiB",m.free_pages*4,m.total_pages*4);
    format(info[4],80,"%zu bytes   (peak %zu)",m.heap_bytes,m.heap_peak);
    format(info[5],80,"%zu / %d entries, %zu bytes",fs_count(),FS_MAX_ENTRIES,fs_bytes());
    format(info[6],80,"%lu",irq_count(0));
    format(info[7],80,"%lu / %lu IRQs",irq_count(1),irq_count(12));
    format(info[8],80,"%lu",input_dropped());
    format(info[9],80,"%d",count);
    for (int i=0; i<10; i++) {
        int ty = y+78+i*28;
        text(x,ty,BODY,MUTED,labels[i]);
        text(x+170,ty,BODY,i == 3 ? accent : INK,info[i]);
    }
    return true;
}

bool settings_ui(struct ui_event e) {
    static const uint32_t colors[] = {0xffb36b,0xf09d8b,0xadd5b6,0xc5b9ed};
    static const char *names[] = {"Accent", "Large pointer", "Mouse speed", "Clock", "About"};
    const char *choices[] = {"", big_pointer ? "On" : "Off",
                             sensitivity == 1 ? "1x" : "2x", clock_24 ? "24 hours" : "12 hours",
                             "System"};
    struct rect b = e.area;
    if (e.action == DRAW) {
        text(b.x+24,b.y+22,LARGE,INK,"Preferences");
        text(b.x+24,b.y+b.h-33,SMALL,MUTED,"Settings and documents are stored in RAM until reboot.");
    }
    for (int i=0; i<5; i++) {
        int y = b.y+66+i*46;
        if (e.action == DRAW) text(b.x+24,y+9,BODY,INK,names[i]);
        if (!i) {
            for (int j=0; j<4; j++) {
                int cx = b.x+b.w-164+38*j;
                if (e.action == DRAW) {
                    if (accent == colors[j]) circle(cx,y+16,15,INK);
                    circle(cx,y+16,13,BG);
                    circle(cx,y+16,11,colors[j]);
                } else if (e.action == CLICK && inside((struct rect){cx-15,y,30,32},e.x,e.y))
                    accent = colors[j];
            }
            continue;
        }
        struct rect choose = {b.x+b.w-158,y,128,34};
        if (e.action == DRAW) button(choose,choices[i],false);
        else if (e.action == CLICK && inside(choose,e.x,e.y)) {
            if (i == 1) big_pointer = !big_pointer;
            if (i == 2) sensitivity = 3-sensitivity;
            if (i == 3) clock_24 = !clock_24;
            if (i == 4) launch(SYSTEM);
        }
    }
    return true;
}
