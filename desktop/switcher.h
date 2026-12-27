#ifndef YUTI_SWITCHER_H
#define YUTI_SWITCHER_H

#include "shell.h"

bool switching(void);
void switch_begin(const enum app *order, int visible, bool reverse);
void switch_draw(struct rect dirty);
void switch_key(struct input_event key);
void switch_pointer(bool pressed, int wheel);

#endif
