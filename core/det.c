/* Deterministic mode (YGO_DET=1): a virtual clock plus a cooperative scheduler that lets exactly one
 * game thread run at a time and switches only where Windows code would block. Time moves only when
 * every thread is waiting, in 1 ms steps, and the sound mixer is ticked by that clock. Same input
 * script in, same frames and memory out, on any machine. */
#define _GNU_SOURCE
#include "win.h"
#include <pthread.h>
#include <unistd.h>

int g_det;
static uint64_t g_vt_us = 1000000;          /* starts at 1000 ms like the wall clock does */
static pthread_mutex_t g_lock = PTHREAD_MUTEX_INITIALIZER;

struct gthr {
    pthread_cond_t cv;
    int used, done, suspended, waiting, woke_ok;
    int (*ready)(void *); void *arg;
    uint64_t deadline;
};
#define MAXTHR 256
static struct gthr g_thr[MAXTHR];
static int g_nthr, g_cur;
static int g_spin;
static void (*g_audio_tick)(int frames);
static uint64_t g_audio_frames;

uint32_t det_now_ms(void) { return (uint32_t)(g_vt_us / 1000); }

static void advance_1ms(void) {
    g_vt_us += 1000;
    uint64_t want = g_vt_us * 441 / 10000;   /* 44100 Hz */
    if (g_audio_tick && want > g_audio_frames) { int n = want - g_audio_frames; g_audio_frames = want; g_audio_tick(n); }
}
void det_set_audio_tick(void (*fn)(int)) { g_audio_tick = fn; g_audio_frames = g_vt_us * 441 / 10000; }

static int runnable(struct gthr *t) {
    if (!t->used || t->done || t->suspended) return 0;
    if (!t->waiting) return 1;
    if (t->ready && t->ready(t->arg)) { t->woke_ok = 1; return 1; }
    if (g_vt_us >= t->deadline) { t->woke_ok = t->ready == NULL; return 1; }
    return 0;
}
/* Hand the baton to the next runnable thread after `me` (round robin, me last), moving the clock
 * forward while nobody can run. Called with g_lock held. */
static void pick_next(int me) {
    for (uint64_t stalled = 0;; stalled++) {
        for (int k = 1; k <= g_nthr; k++) {
            int i = (me + k) % g_nthr;
            if (runnable(&g_thr[i])) { g_thr[i].waiting = 0; g_cur = i; if (i != me) pthread_cond_signal(&g_thr[i].cv); return; }
        }
        if (stalled > 600000) yfatal("deterministic scheduler: every thread blocked for 10 virtual minutes");
        advance_1ms();
    }
}
static void wait_turn(int me) { while (g_cur != me) pthread_cond_wait(&g_thr[me].cv, &g_lock); }

int det_wait(int (*ready)(void *), void *arg, DWORD ms) {
    pthread_mutex_lock(&g_lock);
    int me = g_cur; struct gthr *t = &g_thr[me];
    g_spin = 0;
    if (ready && ready(arg)) { pthread_mutex_unlock(&g_lock); return 1; }
    t->waiting = 1; t->ready = ready; t->arg = arg; t->woke_ok = 0;
    t->deadline = ms == 0xFFFFFFFF ? UINT64_MAX : g_vt_us + (uint64_t)ms * 1000;
    pick_next(me);
    wait_turn(me);
    int ok = t->woke_ok;
    pthread_mutex_unlock(&g_lock);
    return ok;
}
void det_sleep(DWORD ms) { det_wait(NULL, NULL, ms ? ms : 1); }
/* Sleep(0) and zero-timeout polls: let other threads run without moving the clock, but a thread
 * that keeps polling on its own eventually lets time pass. */
void det_yield(void) {
    if (++g_spin >= 64) { det_idle(); return; }
    pthread_mutex_lock(&g_lock);
    int me = g_cur; struct gthr *t = &g_thr[me];
    t->waiting = 1; t->ready = NULL; t->woke_ok = 0; t->deadline = g_vt_us;
    pick_next(me);
    wait_turn(me);
    pthread_mutex_unlock(&g_lock);
}
void det_idle(void) { det_wait(NULL, NULL, 1); }
void det_time_query(void) { if (++g_spin >= 64) det_idle(); }

/* threads: index 0 is the main thread */
int det_thread_new(int suspended) {
    pthread_mutex_lock(&g_lock);
    int i = 1;
    while (i < g_nthr && !g_thr[i].done) i++;   /* reuse a finished slot, like Windows reuses thread ids */
    if (i == g_nthr) { if (g_nthr >= MAXTHR) yfatal("too many threads"); g_nthr++; }
    struct gthr *t = &g_thr[i];
    memset(t, 0, sizeof *t);
    pthread_cond_init(&t->cv, NULL); t->used = 1; t->suspended = suspended;
    pthread_mutex_unlock(&g_lock);
    return i;
}
void det_thread_enter(int i) { pthread_mutex_lock(&g_lock); wait_turn(i); pthread_mutex_unlock(&g_lock); }
void det_thread_resume(int i) { pthread_mutex_lock(&g_lock); g_thr[i].suspended = 0; pthread_mutex_unlock(&g_lock); }
void det_thread_exit(void) {
    pthread_mutex_lock(&g_lock);
    int me = g_cur; g_thr[me].done = 1;
    pick_next(me);
    pthread_mutex_unlock(&g_lock);
}
int det_current(void) { return g_cur; }
/* in a forked child only the current thread is left */
void det_forked(void) { for (int i = 0; i < g_nthr; i++) if (i != g_cur) g_thr[i].done = 1; }

void det_init(void) {
    g_det = 1;
    pthread_cond_init(&g_thr[0].cv, NULL); g_thr[0].used = 1; g_nthr = 1; g_cur = 0;
}

/* ---------------- per-frame state hashes ---------------- */
static FILE *g_trace_out;
static uint32_t g_presents, g_heap_every = 30;
static uint64_t g_audio_hash = 1469598103934665603ull;
struct span { const uint8_t *p; size_t n; };
static struct span g_data[8]; static int g_ndata;

static uint64_t hash_bytes(const void *p, size_t n, uint64_t seed) {
    const uint64_t *w = p; size_t k = n / 8;
    uint64_t a = seed ^ 0x9E3779B97F4A7C15ull, b = seed + n, c = ~seed, d = seed * 31;
    size_t i = 0;
    for (; i + 4 <= k; i += 4) {
        a = (a ^ w[i]) * 0xff51afd7ed558ccdull; a ^= a >> 29;
        b = (b ^ w[i + 1]) * 0xc4ceb9fe1a85ec53ull; b ^= b >> 31;
        c = (c ^ w[i + 2]) * 0xff51afd7ed558ccdull; c ^= c >> 29;
        d = (d ^ w[i + 3]) * 0xc4ceb9fe1a85ec53ull; d ^= d >> 31;
    }
    for (; i < k; i++) { a = (a ^ w[i]) * 0xff51afd7ed558ccdull; a ^= a >> 29; }
    const uint8_t *t = (const uint8_t *)p + k * 8;
    for (size_t j = 0; j < n % 8; j++) { b = (b ^ t[j]) * 0x100000001b3ull; }
    uint64_t h = a ^ (b * 3) ^ (c * 5) ^ (d * 7);
    h ^= h >> 33; h *= 0xff51afd7ed558ccdull; h ^= h >> 33;
    return h;
}
static void heap_dump(void);
void det_audio_hash(const int16_t *st, int frames) { g_audio_hash = hash_bytes(st, frames * 4, g_audio_hash); }

void det_trace_add_data(const void *p, size_t n) { if (g_ndata < 8) { g_data[g_ndata].p = p; g_data[g_ndata].n = n; g_ndata++; } }
int det_trace_data(int i, const void **p, size_t *n) { if (i >= g_ndata) return 0; *p = g_data[i].p; *n = g_data[i].n; return 1; }
void det_trace_off(void) { g_trace_out = NULL; }
void det_trace_init(void) {
    const char *f = getenv("YGO_STATE_TRACE");
    if (f && !(g_trace_out = fopen(f, "w"))) yfatal("cannot write %s", f);
    if (getenv("YGO_HEAP_EVERY")) g_heap_every = atoi(getenv("YGO_HEAP_EVERY"));
}
void det_trace_present(const uint32_t *px, size_t npx) {
    if (!g_trace_out) return;
    g_presents++;
    uint64_t fb = hash_bytes(px, npx * 4, 0), mem = 0;
    for (int i = 0; i < g_ndata; i++) mem = hash_bytes(g_data[i].p, g_data[i].n, mem);
    fprintf(g_trace_out, "%u t=%u fb=%016llx data=%016llx au=%016llx", g_presents, now_ms(), (unsigned long long)fb, (unsigned long long)mem, (unsigned long long)g_audio_hash);
    if (g_heap_every && g_presents % g_heap_every == 0) {
        uint8_t *lo, *hi; ymalloc_span(&lo, &hi);
        fprintf(g_trace_out, " heap=%016llx", (unsigned long long)hash_bytes(lo, hi - lo, 0));
    }
    fputc('\n', g_trace_out);
    heap_dump();
}
/* YGO_HEAP_DUMP=N writes the heap span at present N to heap_N.bin and the game's writable sections (YGO_DUMP_EXIT=1 stops the run right after)
 * to data_N_<addr>.bin, for finding what differs */
static void heap_dump(void) {
    static int at = -1; if (at < 0) at = getenv("YGO_HEAP_DUMP") ? atoi(getenv("YGO_HEAP_DUMP")) : 0;
    if (!at || g_presents != (uint32_t)at) return;
    uint8_t *lo, *hi; ymalloc_span(&lo, &hi);
    char name[64]; snprintf(name, sizeof name, "heap_%u.bin", g_presents);
    FILE *f = fopen(name, "wb"); if (f) { fwrite(lo, 1, hi - lo, f); fclose(f); }
    for (int i = 0; i < g_ndata; i++) {
        snprintf(name, sizeof name, "data_%u_%08x.bin", g_presents, (unsigned)(uintptr_t)g_data[i].p);
        if ((f = fopen(name, "wb"))) { fwrite(g_data[i].p, 1, g_data[i].n, f); fclose(f); }
    }
    if (getenv("YGO_DUMP_EXIT")) { det_trace_flush(); _exit(0); }
}
extern void _mcleanup(void) __attribute__((weak));   /* gprof builds (EXTRA=-pg) write gmon.out here */
void det_trace_flush(void) {
    if (g_trace_out) fflush(g_trace_out);
    coverage_dump(); interp_profile_dump(); check_done();
    static int once; if (_mcleanup && !once++) _mcleanup();
}
