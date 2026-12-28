#include "desktop/shell.h"
#include "desktop/activity.h"
#include "preferences.h"
#include <yuti/fs.h>
#include <yuti/home.h>
#include <yuti/memory.h>
#include <yuti/log.h>
#include <yuti/scheduler.h>

static enum { OVERVIEW, APPLICATIONS, WORKERS, ACTIVITY } view;

void open_tasks(void) {
    view = APPLICATIONS;
    launch(SYSTEM);
}

/* Kernel IDs and application slots are separate namespaces. This view
 * reads a scheduler snapshot and never dispatches any window actions. */
static void workers_view(struct rect b) {
    struct worker_info workers[WORKER_LIMIT];
    size_t count = worker_list(workers);
    int x = b.x+26, right = b.x+b.w-26, y = b.y+98;
    text(x,b.y+22,LARGE,INK,"Kernel workers");
    text(x,b.y+63,BODY,MUTED,"Cooperative scheduler   /   Read only");
    text(x,y,SMALL,DIM,"ID");
    text(x+94,y,SMALL,DIM,"WORKER");
    text(x+202,y,SMALL,DIM,"STATE");
    text(right-measure(SMALL,"SWITCHES"),y,SMALL,DIM,"SWITCHES");
    line(x,y+22,right,y+22,BORDER);
    for (size_t i = 0; i < count; ++i) {
        char id[12], switches[24];
        format(id,sizeof id,"%u",workers[i].id);
        format(switches,sizeof switches,"%lu",workers[i].switches);
        int top = y+32+30*(int)i;
        text(x,top,SMALL,accent,id);
        struct rect previous = clip_to((struct rect){x+94,top,102,22});
        text(x+94,top,BODY,INK,workers[i].name);
        restore_clip(previous);
        text(x+202,top,SMALL,MUTED,workers[i].state);
        text(right-measure(SMALL,switches),top,SMALL,INK,switches);
    }
}

bool system_ui(struct ui_event e) {
    struct rect b = e.area;
    struct rect toggle = {b.x+b.w-166,b.y+17,140,34};
    struct rect workers = {toggle.x-118,toggle.y,110,34};
    if (e.action == CLOSE) {
        view = OVERVIEW;
        return true;
    }
    bool tasks = view == APPLICATIONS || view == WORKERS;
    if (e.action == DRAW) {
        button(toggle,view == OVERVIEW ? "Task Manager" : "Overview",false);
        if (tasks)
            button(workers,view == WORKERS ? "Apps (W)" : "Workers (W)",false);
        else if (view == OVERVIEW)
            button(workers,"Activity (P)",false);
    }
    if (!tasks && ((view == OVERVIEW && e.action == CLICK && inside(workers,e.x,e.y)) ||
                   (e.action == KEY && e.key == KEY_P && !e.repeat))) {
        view = view == ACTIVITY ? OVERVIEW : ACTIVITY;
        return true;
    }
    if (tasks && ((e.action == CLICK && inside(workers,e.x,e.y)) ||
                             (e.action == KEY && e.key == KEY_W))) {
        view = view == WORKERS ? APPLICATIONS : WORKERS;
        return true;
    }
    if ((e.action == CLICK && inside(toggle,e.x,e.y)) ||
        (e.action == KEY && (e.key == KEY_TAB || (view != OVERVIEW && e.key == KEY_ESC)))) {
        view = view == OVERVIEW ? APPLICATIONS : OVERVIEW;
        return true;
    }
    if (view == ACTIVITY) {
        if (e.action == DRAW) activity_draw(b);
        return true;
    }
    if (view == WORKERS) {
        if (e.action == DRAW) workers_view(b);
        return true;
    }
    if (view == APPLICATIONS) {
        tasks_view(e);
        return true;
    }
    if (e.action != DRAW) return true;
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

static bool storage;

void open_storage(void) {
    storage = true;
    launch(SETTINGS);
}

static void storage_view(struct ui_event e) {
    struct rect b = e.area;
    struct rect save = {b.x+b.w-178, b.y+b.h-63, 154, 38};
    bool enabled = home_writable() && (fs_home_dirty() || !home_generation() ||
                                       home_state() == HOME_RECOVERED);
    if (enabled && ((e.action == CLICK && inside(save, e.x, e.y)) ||
                    (e.action == KEY && !e.repeat && e.key == KEY_S && (e.mods & MOD_CTRL)))) {
        home_save();
        notify(home_message());
    }
    if (e.action != DRAW) return;
    int x = b.x+24, y = b.y+66, w = b.w-48;
    text(x,b.y+22,LARGE,INK,"Home storage");
    round_box((struct rect){x,y,w,86},10,PANEL);

    // Disk outline and indicator reflect the current device state.
    bool error = !home_writable() && home_state() != HOME_RAM;
    uint32_t color = error ? DANGER : home_writable() ? accent : MUTED;
    round_box((struct rect){x+19,y+28,39,30},5,color);
    round_box((struct rect){x+21,y+30,35,26},3,PANEL);
    fill((struct rect){x+20,y+42,37,2},color);
    circle(x+48,y+50,2,color);
    line(x+26,y+50,x+36,y+50,color);
    text(x+76,y+19,BOLD,INK,home_writable() ? "Home disk   /   2 MiB" :
         error ? "Disk unavailable" : "Temporary storage");
    const char *detail = home_message();
    char latest[64];
    if (home_writable() && home_generation() && home_state() != HOME_RECOVERED) {
        format(latest,sizeof latest,"Snapshot #%u   /   %s",home_generation(),
               fs_home_dirty() ? "Changes in RAM" : "Up to date");
        detail = latest;
    }
    text(x+76,y+48,BODY,color,detail);

    struct home_usage usage = fs_home_usage();
    const char *labels[] = {"Files", "Folders", "Total size"};
    size_t values[] = {usage.files, usage.folders, usage.bytes};
    for (int i=0; i<3; ++i) {
        int col = x+i*w/3;
        char value[24];
        format(value,sizeof value,"%zu%s",values[i],i == 2 ? " B" : "");
        if (i) line(col,y+110,col,y+156,BORDER);
        text(col+16,y+108,SMALL,MUTED,labels[i]);
        text(col+16,y+130,LARGE,INK,value);
    }
    line(x,y+178,x+w-1,y+178,BORDER);
    if (home_writable()) {
        if (enabled) {
            text(x,save.y,SMALL,INK,"Includes saved files in " FS_HOME ".");
            text(x,save.y+23,SMALL,MUTED,"Save in Notes and Paint first.");
            button(save,"Save snapshot",true);
        } else {
            text(x,save.y,BODY,INK,"Your Home files will return on restart.");
            text(x,save.y+25,SMALL,MUTED,"Take a new snapshot after making changes.");
        }
    } else {
        text(x,save.y,BODY,INK,error ? "Disk writes disabled. Changes stay in RAM." :
                                      "Start with make run-home to keep snapshots.");
        text(x,save.y+25,SMALL,MUTED,"Only saved files in " FS_HOME " can be included.");
    }
}

static const uint32_t colors[ACCENTS] = {0xffb36b,0xf09d8b,0xadd5b6,0xc5b9ed};

void restore_preferences(bool startup) {
    struct preferences value;
    const char *error = preferences_load(&value);
    if (error) {
        if (!startup) notify(error);
        return;
    }
    accent = colors[value.color];
    big_pointer = value.large;
    sensitivity = (int)value.speed;
    clock_24 = value.clock24;
    dock_motion = value.motion;
    if (!startup) notify("Loaded Yuti.prefs from Home");
}

static void store_preferences(void) {
    unsigned i = 0;
    while (i < ACCENTS && colors[i] != accent) ++i;
    struct preferences value = {
        .color = i, .large = big_pointer, .speed = (unsigned)sensitivity,
        .clock24 = clock_24, .motion = dock_motion
    };
    const char *error = preferences_save(&value);
    if (error) notify(error);
    else notify(home_writable() ? "Saved in Home. Take a snapshot to keep settings." :
                                  "Saved Yuti.prefs in RAM until restart.");
}

bool settings_ui(struct ui_event e) {
    if (e.action == CLOSE) {
        storage = false;
        return true;
    }
    struct rect toggle = {e.area.x+e.area.w-150, e.area.y+17, 126, 34};
    if (e.action == DRAW)
        button(toggle,storage ? "Preferences" : "Storage",false);
    if ((e.action == CLICK && inside(toggle,e.x,e.y)) ||
        (e.action == KEY && storage && e.key == KEY_ESC)) {
        storage = !storage;
        return true;
    }
    if (storage) {
        storage_view(e);
        return true;
    }
    static const char *names[] = {"Accent", "Large pointer", "Mouse speed", "Clock", "Dock motion"};
    const char *choices[] = {"", big_pointer ? "On" : "Off",
                             sensitivity == 1 ? "1x" : "2x", clock_24 ? "24 hours" : "12 hours",
                             dock_motion ? "On" : "Off"};
    struct rect b = e.area;
    struct rect about = {toggle.x-98,toggle.y,88,34};
    struct rect save = {b.x+b.w-126,b.y+b.h-46,102,32};
    struct rect load = {save.x-80,save.y,72,32};
    bool shortcut = e.action == KEY && (e.mods & MOD_CTRL) && !e.repeat;
    if ((e.action == CLICK && inside(save,e.x,e.y)) || (shortcut && e.key == KEY_S)) {
        store_preferences();
        return true;
    }
    if ((e.action == CLICK && inside(load,e.x,e.y)) || (shortcut && e.key == KEY_O)) {
        restore_preferences(false);
        return true;
    }
    if (e.action == DRAW) {
        text(b.x+24,b.y+22,LARGE,INK,"Preferences");
        button(about,"System",false);
        text(b.x+24,save.y+9,SMALL,MUTED,home_writable() ?
             "Save, then snapshot to keep." : "Home is in RAM until restart.");
        button(load,"Load",false);
        button(save,"Save preset",false);
    }
    if (e.action == CLICK && inside(about,e.x,e.y)) {
        launch(SYSTEM);
        return true;
    }
    for (int i=0; i<5; i++) {
        int y = b.y+66+i*46;
        if (e.action == DRAW) text(b.x+24,y+9,BODY,INK,names[i]);
        if (!i) {
            for (int j=0; j<ACCENTS; j++) {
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
            if (i == 4) dock_motion = !dock_motion;
        }
    }
    return true;
}
