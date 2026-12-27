#ifndef YUTI_INPUT_PS2_H
#define YUTI_INPUT_PS2_H

#include <stdbool.h>

/* Called only with interrupts disabled. */
struct ps2_devices { bool keyboard, mouse; };
struct ps2_devices ps2_init(void);
void ps2_interrupt(void);
bool ps2_pending(void);

#endif
