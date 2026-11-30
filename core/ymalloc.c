/* Allocator for everything the game can see a pointer to. It lives in one region at a fixed
 * address and hands out blocks in a purely sequence-determined way, so two runs that make the
 * same calls get the same addresses (no ASLR, no glibc arenas). The web build uses it too. */
#define _GNU_SOURCE
#include "win.h"
#include <pthread.h>
#include <sys/mman.h>

#define REGION_BASE HEAP_BASE
#define REGION_SIZE HEAP_SIZE
#define HDR 16
#define SMALL_MAX 1024
#define MED_MAX (256 << 10)
#define NCLASS 128

struct hdr { uint32_t size; uint32_t cls; uint32_t start; uint32_t total; };   /* cls 0xffff = large */
struct lfree { uint32_t start, total; struct lfree *next; };

static uint8_t *g_base, *g_top, *g_end;
static void *g_free[NCLASS];
static struct lfree *g_large;     /* address-ordered free list of large spans */
static pthread_mutex_t g_mlock = PTHREAD_MUTEX_INITIALIZER;

static void region_init(void) {
#ifdef __EMSCRIPTEN__
    g_base = (uint8_t *)REGION_BASE;
#else
    g_base = mmap((void *)REGION_BASE, REGION_SIZE, PROT_READ | PROT_WRITE | PROT_EXEC,
                  MAP_PRIVATE | MAP_ANONYMOUS | MAP_NORESERVE | MAP_FIXED_NOREPLACE, -1, 0);
#endif
    if (g_base != (void *)REGION_BASE) yfatal("cannot map the game heap at %08x", REGION_BASE);
    g_top = g_base; g_end = g_base + REGION_SIZE;
}
static int class_of(size_t n, size_t *bsize) {
    if (n <= SMALL_MAX) { size_t b = (n + 15) & ~(size_t)15; if (!b) b = 16; *bsize = b; return b / 16 - 1; }  /* 0..63 */
    int c = 64; size_t b = 1024;
    for (;;) { for (int q = 5; q <= 8; q++, c++) { size_t s = b / 4 * q; if (n <= s) { *bsize = s; return c; } } b *= 2; }
}
static uint8_t *bump(size_t n, size_t align) {
    uintptr_t p = ((uintptr_t)g_top + HDR + align - 1) & ~(uintptr_t)(align - 1);
    if (p + n > (uintptr_t)g_end) yfatal("game heap exhausted (%zu bytes requested)", n);
    g_top = (uint8_t *)(p + n);
    return (uint8_t *)p;
}
static void large_release(uint32_t start, uint32_t total) {
    struct lfree **pp = &g_large, *prev = NULL;
    while (*pp && (*pp)->start < start) { prev = *pp; pp = &(*pp)->next; }
    struct lfree *nx = *pp;
    if (prev && prev->start + prev->total == start) {
        prev->total += total;
        if (nx && prev->start + prev->total == nx->start) { prev->total += nx->total; prev->next = nx->next; }
        return;
    }
    struct lfree *f = (struct lfree *)(uintptr_t)start;
    f->start = start; f->total = total; f->next = nx;
    if (nx && start + total == nx->start) { f->total += nx->total; f->next = nx->next; }
    *pp = f;
}
static void *large_alloc(size_t n, size_t align, int *fresh) {
    size_t need = (n + 4095) & ~(size_t)4095;
    for (struct lfree **pp = &g_large; *pp; pp = &(*pp)->next) {
        struct lfree *f = *pp;
        uintptr_t p = ((uintptr_t)f->start + HDR + align - 1) & ~(uintptr_t)(align - 1);
        uintptr_t end = (uintptr_t)f->start + f->total;
        if (p + need > end) continue;
        uint32_t fstart = f->start; struct lfree *next = f->next;
        *pp = next;
        uintptr_t blk = p - HDR;
        if (blk > fstart && blk - fstart >= 4096) { large_release(fstart, (blk & ~(uintptr_t)4095) - fstart); blk &= ~(uintptr_t)4095; }
        else blk = fstart;
        uintptr_t tail = (p + need + 4095) & ~(uintptr_t)4095;
        if (end - tail >= 65536) large_release(tail, end - tail); else tail = end;
        struct hdr *h = (struct hdr *)(p - HDR);
        h->size = n; h->cls = 0xffff; h->start = blk; h->total = tail - blk;
        *fresh = 0;
        return (void *)p;
    }
    uint8_t *p = bump(need, align < 4096 ? 4096 : align);
    g_top = (uint8_t *)(((uintptr_t)g_top + 4095) & ~(uintptr_t)4095);
    struct hdr *h = (struct hdr *)(p - HDR);
    h->size = n; h->cls = 0xffff; h->start = (uintptr_t)p - HDR; h->total = (uintptr_t)g_top - h->start;
    *fresh = 1;
    return p;
}
static void *alloc_locked(size_t n, size_t align, int *fresh) {
    if (!g_base) region_init();
    if (n > MED_MAX || align > 16) return large_alloc(n, align, fresh);
    size_t bs; int c = class_of(n, &bs);
    void *p = g_free[c];
    if (p) { g_free[c] = *(void **)p; *fresh = 0; }
    else { p = bump(bs, 16); *fresh = 1; }
    struct hdr *h = (struct hdr *)((uint8_t *)p - HDR);
    h->size = n; h->cls = c; h->start = 0; h->total = bs;
    return p;
}
void *ymalloc_aligned(size_t n, size_t align) {
    int fresh; pthread_mutex_lock(&g_mlock); void *p = alloc_locked(n, align, &fresh); pthread_mutex_unlock(&g_mlock); return p;
}
void *ymalloc(size_t n) { return ymalloc_aligned(n, 16); }
void *ycalloc(size_t a, size_t b) {
    size_t n = a * b; int fresh;
    pthread_mutex_lock(&g_mlock); void *p = alloc_locked(n, 16, &fresh); pthread_mutex_unlock(&g_mlock);
    if (!fresh) memset(p, 0, n);
    return p;
}
void yfree(void *p) {
    if (!p) return;
    if ((uint8_t *)p < g_base || (uint8_t *)p >= g_end) yfatal("yfree of a pointer outside the game heap: %p", p);
    struct hdr *h = (struct hdr *)((uint8_t *)p - HDR);
    pthread_mutex_lock(&g_mlock);
    if (h->cls == 0xffff) large_release(h->start, h->total);
    else { *(void **)p = g_free[h->cls]; g_free[h->cls] = p; }
    pthread_mutex_unlock(&g_mlock);
}
size_t ysize(void *p) { return p ? ((struct hdr *)((uint8_t *)p - HDR))->size : 0; }
void *yrealloc(void *p, size_t n) {
    if (!p) return ymalloc(n);
    struct hdr *h = (struct hdr *)((uint8_t *)p - HDR);
    size_t cap = h->cls == 0xffff ? h->start + h->total - (uintptr_t)p : h->total;
    if (n <= cap) { h->size = n; return p; }
    void *q = ymalloc(n); memcpy(q, p, h->size); yfree(p); return q;
}
void ymalloc_span(uint8_t **lo, uint8_t **hi) { *lo = g_base; *hi = g_top; }
void *ycalloc_aligned(size_t n, size_t align) {
    int fresh; pthread_mutex_lock(&g_mlock); void *p = alloc_locked(n, align, &fresh); pthread_mutex_unlock(&g_mlock);
    if (!fresh) memset(p, 0, n);
    return p;
}

/* Thread stacks get their own fixed region: deterministic addresses, but kept out of the heap hash
 * because glibc keeps its per-thread bookkeeping at the top of each stack. */
static uint8_t *g_stacks; static int g_stack_used[STACK_SLOTS];
void *ystack_alloc(void) {
    pthread_mutex_lock(&g_mlock);
    if (!g_stacks) {
#ifdef __EMSCRIPTEN__
        g_stacks = (uint8_t *)STACK_BASE;
#else
        g_stacks = mmap((void *)STACK_BASE, STACK_SLOT * STACK_SLOTS, PROT_READ | PROT_WRITE | PROT_EXEC,
                        MAP_PRIVATE | MAP_ANONYMOUS | MAP_NORESERVE | MAP_FIXED_NOREPLACE, -1, 0);
#endif
        if (g_stacks != (void *)STACK_BASE) yfatal("cannot map thread stacks at %08x", STACK_BASE);
    }
    int i = 0; while (i < STACK_SLOTS && g_stack_used[i]) i++;
    if (i == STACK_SLOTS) yfatal("out of thread stacks");
    g_stack_used[i] = 1;
    pthread_mutex_unlock(&g_mlock);
    return g_stacks + (size_t)i * STACK_SLOT;
}
void ystack_free(void *p) { pthread_mutex_lock(&g_mlock); g_stack_used[((uint8_t *)p - g_stacks) / STACK_SLOT] = 0; pthread_mutex_unlock(&g_mlock); }
