#ifndef YUTI_GRAPHICS_H
#define YUTI_GRAPHICS_H
#include <yuti/ui.h>

struct limine_framebuffer;
extern int width, height;
void display_init(const struct limine_framebuffer *fb);
struct rect intersection(struct rect a, struct rect b);
void present(struct rect dirty);
void splash(void);
void prepare_wallpaper(void);
void wallpaper(struct rect dirty);
void icon(enum app app, int x, int y, uint32_t color);
void shade(struct rect area, uint32_t color, unsigned alpha);

_Noreturn void desktop(void);
bool terminal_ui(struct ui_event e);
bool search_ui(struct ui_event e);
bool system_ui(struct ui_event e);
bool settings_ui(struct ui_event e);
#endif
