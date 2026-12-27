#ifndef YUTI_HOME_H
#define YUTI_HOME_H

#include <stdbool.h>
#include <stdint.h>

/* Single main thread. Call home_init once, immediately after fs_init. */
enum home_state {
    HOME_RAM, HOME_REJECTED, HOME_DAMAGED, HOME_IO_ERROR,
    HOME_BLANK, HOME_RESTORED, HOME_RECOVERED, HOME_SAVED, HOME_INCOMPATIBLE
};

void home_init(void);
enum home_state home_state(void);
const char *home_message(void);
uint32_t home_generation(void);
bool home_writable(void);
bool home_save(void);

#endif
