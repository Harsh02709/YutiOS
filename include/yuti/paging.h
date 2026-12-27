#ifndef YUTI_PAGING_H
#define YUTI_PAGING_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/* Call once after memory_init on the boot CPU. No calls from IRQ handlers. */
void paging_init(uintptr_t hhdm);

/* Zero-filled kernel data pages, virtually contiguous, guarded on both sides.
 * The arena owns the frames. Never pass translations to page_free. */
void *vm_alloc(size_t pages);       /* NULL for zero size or exhaustion */
bool vm_free(void *base);           /* accepts only a live allocation start */
uint64_t vm_translate(const void *address);  /* 0 outside live arena mappings */

#endif
