/* Supply simulated CR3 values to the internal helpers. No privileged
 * instructions execute here. QEMU checks the real root switches. */
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include "../../memory/paging.c"

enum { RAM_PAGES = 64 };
static _Alignas(PAGE_SIZE) uint64_t ram[RAM_PAGES][ENTRIES];
static const uint8_t sample[] = {0x31, 0xc0, 0xcd, 0x80};
static const uint64_t zero[ENTRIES];

_Noreturn void panic(const char *fmt, ...) { (void)fmt; abort(); }
void klog(const char *level, const char *fmt, ...) { (void)level; (void)fmt; }

static uint64_t *table(uint64_t entry) {
    size_t page = (entry & FRAME) / PAGE_SIZE;
    assert(page > 1 && page < RAM_PAGES);
    return ram[page];
}

static uint64_t *child(uint64_t *parent, unsigned index) {
    assert((parent[index] & ~FRAME) == (PRESENT | USER | WRITE));
    return table(parent[index]);
}

static void check_layout(uint64_t root, const uint64_t *original) {
    uint64_t *top = table(root), *a = child(top,0), *b = child(a,0), *c = child(b,2);
    for (unsigned i = 0; i < ENTRIES; ++i) {
        if (i && i < 256) assert(!top[i]);
        if (i >= 256) assert(top[i] == (original[i] & ~(uint64_t)USER));
        if (i) assert(!a[i]);
        if (i != 2) assert(!b[i]);
        if (i != 0 && i != 3) assert(!c[i]);
    }
    assert((c[0] & ~FRAME) == (PRESENT | USER));
    assert((c[3] & ~FRAME) == (PRESENT | USER | WRITE | NX));
    assert(!memcmp(table(c[0]),sample,sizeof sample));
    assert(!memcmp((uint8_t *)table(c[0])+sizeof sample,zero,PAGE_SIZE-sizeof sample));
    assert(!memcmp(table(c[3]),zero,PAGE_SIZE));
    table(c[3])[ENTRIES-1] = UINT64_MAX;
}

int main(void) {
    memset(ram,0xa5,sizeof ram);
    direct = (uintptr_t)ram;
    struct memory_region region = {2*PAGE_SIZE,sizeof ram - 2*PAGE_SIZE};
    assert(memory_init(&region,1,direct));
    kernel_root = PAGE_SIZE;
    uint64_t original[ENTRIES];
    for (unsigned i=0; i<ENTRIES; ++i)
        original[i] = ram[1][i] = (uint64_t)i*PAGE_SIZE | PRESENT | USER | WRITE | NX;
    size_t total = memory_stats().free_pages;
    assert(!build_probe(kernel_root,NULL,1));
    assert(!build_probe(kernel_root,sample,0));
    assert(!build_probe(kernel_root,sample,PAGE_SIZE+1));
    assert(!build_probe(0,sample,sizeof sample));
    assert(!destroy_probe(kernel_root,0));
    assert(memory_stats().free_pages == total);

    /* Simulate failure at every allocation. Release alternating frames
     * so a contiguous run of even two pages is never available. */
    uint64_t held[RAM_PAGES];
    for (size_t i=0; i<total; ++i)
        assert((held[i] = page_alloc(1)));
    for (unsigned i=0; i<6; ++i) {
        assert(!build_probe(kernel_root,sample,sizeof sample));
        assert(memory_stats().free_pages == i && memory_check());
        assert(page_free(held[2*i],1));
    }
    for (unsigned i=0; i<16; ++i) {
        uint64_t root = build_probe(kernel_root,sample,sizeof sample);
        assert(root && !memory_stats().free_pages);
        check_layout(root,original);
        assert(!build_probe(kernel_root,sample,sizeof sample));
        assert(!destroy_probe(root,root)); /* still active */
        assert(!destroy_probe(kernel_root,kernel_root));
        assert(destroy_probe(kernel_root,root));
        assert(!destroy_probe(kernel_root,root));
        assert(memory_stats().free_pages == 6 && memory_check());
        for (unsigned j=0; j<6; ++j) assert(!memcmp(table(held[2*j]),zero,PAGE_SIZE));
        assert(!memcmp(original,ram[1],PAGE_SIZE));
    }
    for (size_t i=0; i<total; ++i)
        if (i >= 12 || i % 2) assert(page_free(held[i],1));
    assert(memory_stats().free_pages == total && memory_check());
    puts("PASS probe page layout, privilege bits, guards, allocation failures and teardown");
    return 0;
}
