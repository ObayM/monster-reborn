/* Host side of the core: publishes frames/audio to the frontend over shared memory, or runs
 * headless (frame dumps + scripted input) for automated testing. */
#define _GNU_SOURCE
#include "win.h"
#include "../common/shm.h"
#include <pthread.h>
#include <sys/mman.h>
#include <unistd.h>
#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#endif
#define STB_IMAGE_WRITE_IMPLEMENTATION
#define STB_IMAGE_WRITE_STATIC
#include "../third_party/stb_image_write.h"

extern BYTE g_keystate[256];
extern int g_cursor_count;
void user32_set_cursor(int x, int y);

static struct ygo_shm *g_shm;
static struct ygo_shm g_local;          /* used when headless */
static pthread_mutex_t g_plock = PTHREAD_MUTEX_INITIALIZER;
static const char *g_dump_dir; static uint32_t g_dump_ms = 1000, g_last_dump, g_dump_n;
static uint32_t g_frames;
static uint32_t g_monkey_start, g_monkey_seed, g_monkey_next, g_monkey_stat, g_monkey_clicks;

/* scripted input for headless tests: lines of "<ms> move X Y | click X Y | rclick X Y | key VK | shot NAME | quit" */
struct script_ev { uint32_t t; char cmd[16]; int a, b; char name[64]; };
static struct script_ev g_script[512]; static int g_nscript, g_script_pos;

static void dump_png(const char *name) {
    static uint8_t rgb[YGO_W * YGO_H * 3];
    for (int i = 0; i < YGO_W * YGO_H; i++) { uint32_t p = g_shm->pixels[i]; rgb[i * 3] = p >> 16; rgb[i * 3 + 1] = p >> 8; rgb[i * 3 + 2] = p; }
    char path[512]; snprintf(path, sizeof path, "%s/%s.png", g_dump_dir, name);
    stbi_write_png(path, YGO_W, YGO_H, 3, rgb, YGO_W * 3);
}
void host_init(void) {
    const char *fd = getenv("YGO_SHM_FD");
#ifdef __EMSCRIPTEN__
    /* the page reads frames and audio and writes input straight into this block of linear memory */
    g_shm = &g_local; g_shm->magic = YGO_SHM_MAGIC;
    MAIN_THREAD_ASYNC_EM_ASM({ if (Module.onShm) Module.onShm($0); }, g_shm);
    if (0) {
#else
    if (fd) {
#endif
        g_shm = mmap(NULL, sizeof *g_shm, PROT_READ | PROT_WRITE, MAP_SHARED, atoi(fd), 0);
        if (g_shm == MAP_FAILED || g_shm->magic != YGO_SHM_MAGIC) yfatal("bad shared memory from frontend");
    } else {
        g_shm = &g_local; g_shm->magic = YGO_SHM_MAGIC;
    }
    g_dump_dir = getenv("YGO_DUMP_DIR");
    if (getenv("YGO_DUMP_MS")) g_dump_ms = atoi(getenv("YGO_DUMP_MS"));
    if (getenv("YGO_MONKEY")) { sscanf(getenv("YGO_MONKEY"), "%u:%u", &g_monkey_start, &g_monkey_seed); if (!g_monkey_seed) g_monkey_seed = 1; ylog("random-input soak test from %u ms, seed %u", g_monkey_start, g_monkey_seed); }
    const char *sc = getenv("YGO_SCRIPT");
    if (sc) {
        FILE *f = fopen(sc, "r"); char line[256];
        while (f && fgets(line, sizeof line, f) && g_nscript < 512) {
            struct script_ev *e = &g_script[g_nscript];
            if (line[0] == '#' || sscanf(line, "%u %15s", &e->t, e->cmd) != 2) continue;
            if (!strcmp(e->cmd, "shot")) sscanf(line, "%*u %*s %63s", e->name); else sscanf(line, "%*u %*s %d %d", &e->a, &e->b);
            g_nscript++;
        }
        if (f) fclose(f);
        ylog("loaded %d scripted input events", g_nscript);
    }
}
void host_present_xrgb(const uint32_t *px, int w, int h, int stride_px) {
    pthread_mutex_lock(&g_plock);
#ifdef __EMSCRIPTEN__   /* straight into canvas byte order (RGBA), so the page only has to copy */
    for (int y = 0; y < h && y < YGO_H; y++) {
        const uint32_t *s = px + y * stride_px; uint32_t *d = g_shm->pixels + y * YGO_W;
        for (int x = 0, n = w < YGO_W ? w : YGO_W; x < n; x++) { uint32_t p = s[x]; d[x] = 0xff000000 | (p & 0xff) << 16 | (p & 0xff00) | (p >> 16 & 0xff); }
    }
#else
    for (int y = 0; y < h && y < YGO_H; y++) memcpy(g_shm->pixels + y * YGO_W, px + y * stride_px, (w < YGO_W ? w : YGO_W) * 4);
#endif
    g_shm->cursor_visible = g_cursor_count >= 0;
    __sync_fetch_and_add(&g_shm->frame_seq, 1);
    g_frames++;
    det_trace_present(w == YGO_W && h == YGO_H && stride_px == YGO_W ? px : g_shm->pixels, YGO_W * YGO_H);   /* before the web swaps colours */
    if (g_dump_dir && now_ms() - g_last_dump >= g_dump_ms) {
        g_last_dump = now_ms();
        char name[32]; snprintf(name, sizeof name, "frame_%04u", g_dump_n++);
        dump_png(name);
    }
    pthread_mutex_unlock(&g_plock);
}
static void mouse_msg(UINT msg, int x, int y, WPARAM wp) { user32_set_cursor(x, y); post_message(g_main_hwnd, msg, wp, (LPARAM)((y << 16) | (x & 0xffff))); }
static void key_event(int vk, int down) {
    g_keystate[vk & 255] = down ? 0x80 : 0;
    post_message(g_main_hwnd, down ? 0x100 : 0x101, vk, down ? 1 : 0xC0000001);
}
static int g_btn_state;
static uint32_t g_release_at; static int g_release_x, g_release_y; /* scripted click: button-up follows a little later */
static uint32_t g_btn_down_at[3], g_key_down_at[256];
/* YGO_WILD=ms:seed: a wilder random player than YGO_MONKEY: keys and both buttons are held long enough to be seen, with
 * ctrl and shift, things get dragged, and the window has to be drawn again as if something had covered it */
RECT g_repaint;
static void wild_input(void) {
    static uint32_t start = -1, seed, next, up_at; static int key, button, x, y, to_x, to_y, steps, away;
    if (start == (uint32_t)-1) { start = 0; if (getenv("YGO_WILD")) sscanf(getenv("YGO_WILD"), "%u:%u", &start, &seed); }
    #define ROLL(n) ((seed = seed * 1664525u + 1013904223u, seed >> 8) % (n))
    #define BUTTON(on) (g_keystate[button] = (on) ? 0x80 : 0, mouse_msg((button == 1 ? 0x201 : 0x204) + !(on), x, y, (on) ? button : 0))
    if (!start || now_ms() < start || now_ms() < next) return;
    next = now_ms() + 60 + ROLL(200);
    if (steps) { x += (to_x - x) / steps; y += (to_y - y) / steps; steps--; mouse_msg(0x200, x, y, button); return; }
    if (button) { BUTTON(0); button = 0; return; }
    if (key) { if (now_ms() < up_at) return; key_event(key, 0); key = 0; return; }
    if (away) { away = 0; post_message(g_main_hwnd, 0x1c, 1, 0); return; }
    uint32_t kind = ROLL(16);
    if (kind < 5) {
        static const uint8_t keys[] = { 'Z', 'Y', 'Z', 'Y', 'X', 'C', 'V', 'A', 'S', 'D', 'Q', 'W', 'E', 'R', 'F', '1', '2', '3', '4', 0x0d, 0x20, 0x25, 0x26, 0x27, 0x28, 0x21, 0x22, 0x23, 0x24,
                                        0x2d, 0x2e, 9, 0x70, 0x71, 0x72, 0x73, 0x74, 0x75, 0x76, 0x77, 0x78, 0x7a, 0x7b, 0x60, 0x61, 0x62, 0x63, 0x64, 0x66, 0x68 };
        key = keys[ROLL(sizeof keys)]; up_at = now_ms() + ROLL(400); key_event(key, 1);
    } else if (kind < 7) { int k = ROLL(2) ? 0x11 : 0x10; key_event(k, !(g_keystate[k] & 0x80) && ROLL(3)); }
    else if (kind == 7 && !ROLL(3)) { away = ROLL(2); if (away) post_message(g_main_hwnd, 0x1c, 0, 0); else post_message(g_main_hwnd, ROLL(2) ? 0x311 : 0x14, 0, 0); }
    else if (kind < 9) {
        for (int i = 0; i < 4; i++) {
            RECT *r = i < 3 ? &g_others[i] : &g_repaint; int size = i < 3 ? 300 : 800;
            r->left = ROLL(YGO_W); r->top = ROLL(YGO_H); r->right = r->left + 1 + ROLL(size); r->bottom = r->top + 1 + ROLL(size);
        }
        if (!ROLL(3)) g_others[0].right = 0;
        post_message(g_main_hwnd, 0x0f, 0, 0);
    } else {
        x = to_x = ROLL(YGO_W); y = to_y = ROLL(YGO_H); mouse_msg(0x200, x, y, 0);
        if (kind == 9) return;
        button = ROLL(4) ? 1 : 2; BUTTON(1);
        if (kind > 13) { steps = 1 + ROLL(6); to_x = ROLL(YGO_W); to_y = ROLL(YGO_H); }
    }
}
void host_pump_input(void) {
    if (!g_main_hwnd) return;
    dplay_poll();
    duel_test();
    wild_input();
    /* events from the frontend */
    while (g_shm->in_head != g_shm->in_tail) {
        struct ygo_event e = g_shm->in[g_shm->in_head % YGO_IN_EVENTS];
        /* the game polls button and key state once a frame, so a quick tap whose release arrives right
         * behind the press would never be seen: hold the release (and everything after it) for a bit */
        uint32_t *down = e.type == YEV_MOUSE_BUTTON && e.a >= 0 && e.a < 3 ? &g_btn_down_at[e.a]
                       : e.type == YEV_KEY && e.a >= 0 && e.a < 256 ? &g_key_down_at[e.a] : NULL;
        if (down && !e.b && now_ms() - *down < 100) break;
        if (down && e.b) *down = now_ms();
        g_shm->in_head++;
        switch (e.type) {
        case YEV_MOUSE_MOVE: mouse_msg(0x200, e.a, e.b, g_btn_state); break;
        case YEV_MOUSE_BUTTON: {
            int bit = e.a == 0 ? 1 : e.a == 1 ? 2 : 0x10;
            if (e.b) g_btn_state |= bit; else g_btn_state &= ~bit;
            g_keystate[e.a == 0 ? 1 : e.a == 1 ? 2 : 4] = e.b ? 0x80 : 0;
            UINT base = e.a == 0 ? 0x201 : e.a == 1 ? 0x204 : 0x207;
            mouse_msg(base + (e.b ? 0 : 1), e.c & 0xffff, (e.c >> 16) & 0xffff, g_btn_state);
            break; }
        case YEV_KEY: key_event(e.a, e.b); break;
        case YEV_CLOSE: post_message(g_main_hwnd, 0x10, 0, 0); break;
        }
    }
    /* random-input soak test */
    if (g_monkey_start && now_ms() >= g_monkey_start && !g_release_at && now_ms() >= g_monkey_next) {
        #define RND() (g_monkey_seed = g_monkey_seed * 1664525u + 1013904223u, g_monkey_seed >> 8)
        int x = RND() % YGO_W, y = RND() % YGO_H, kind = RND() % 20;
        g_monkey_next = now_ms() + 150 + RND() % 450;
        if (kind == 0) { mouse_msg(0x200, x, y, 0); mouse_msg(0x204, x, y, 2); mouse_msg(0x205, x, y, 0); }
        else if (kind == 1) { static const int keys[] = { 0x0d, 0x20, 0x25, 0x26, 0x27, 0x28 }; int k = keys[RND() % 6]; key_event(k, 1); key_event(k, 0); }
        else if (kind < 6) mouse_msg(0x200, x, y, 0);
        else { mouse_msg(0x200, x, y, 0); mouse_msg(0x201, x, y, 1); g_keystate[1] = 0x80; g_release_at = now_ms() + 90; g_release_x = x; g_release_y = y; g_monkey_clicks++; }
        if (now_ms() - g_monkey_stat >= 15000) {
            g_monkey_stat = now_ms();
            uint32_t h = 2166136261u; uint64_t sum = 0;
            for (int i = 0; i < YGO_W * YGO_H; i += 7) { uint32_t p = g_shm->pixels[i] & 0xffffff; h = (h ^ p) * 16777619u; sum += (p >> 16) + ((p >> 8) & 255) + (p & 255); }
            ylog("SOAK clicks=%u frames=%u hash=%08x brightness=%u", g_monkey_clicks, g_frames, h, (unsigned)(sum / (YGO_W * YGO_H / 7 * 3)));
        }
    }
    /* scripted events (headless tests) */
    if (g_release_at && now_ms() >= g_release_at) { g_release_at = 0; g_keystate[1] = 0; mouse_msg(0x202, g_release_x, g_release_y, 0); }
    while (g_script_pos < g_nscript && g_script[g_script_pos].t <= now_ms()) {
        struct script_ev *e = &g_script[g_script_pos++];
        ylog("script: %s %d %d %s", e->cmd, e->a, e->b, e->name);
        if (!strcmp(e->cmd, "move")) mouse_msg(0x200, e->a, e->b, 0);
        else if (!strcmp(e->cmd, "click")) { mouse_msg(0x200, e->a, e->b, 0); mouse_msg(0x201, e->a, e->b, 1); g_keystate[1] = 0x80; g_release_at = now_ms() + 120; g_release_x = e->a; g_release_y = e->b; }
        else if (!strcmp(e->cmd, "rclick")) { mouse_msg(0x200, e->a, e->b, 0); mouse_msg(0x204, e->a, e->b, 2); mouse_msg(0x205, e->a, e->b, 0); }
        else if (!strcmp(e->cmd, "key")) { key_event(e->a, 1); key_event(e->a, 0); }
        else if (!strcmp(e->cmd, "shot") && g_dump_dir) { pthread_mutex_lock(&g_plock); dump_png(e->name); pthread_mutex_unlock(&g_plock); }
        else if (!strcmp(e->cmd, "stat")) {
            /* numeric description of the current frame: checksum, how much changed since the last stat, average colour */
            static uint32_t prev[YGO_W * YGO_H]; uint32_t h = 2166136261u; unsigned changed = 0; uint64_t r = 0, g = 0, b = 0;
            pthread_mutex_lock(&g_plock);
            for (int i = 0; i < YGO_W * YGO_H; i++) { uint32_t p = g_shm->pixels[i] & 0xffffff; h = (h ^ p) * 16777619u; changed += p != prev[i]; prev[i] = p; r += p >> 16; g += (p >> 8) & 255; b += p & 255; }
            pthread_mutex_unlock(&g_plock);
            ylog("STAT frames=%u hash=%08x changed=%.1f%% avg=(%u,%u,%u)", g_frames, h, changed * 100.0 / (YGO_W * YGO_H), (unsigned)(r / (YGO_W * YGO_H)), (unsigned)(g / (YGO_W * YGO_H)), (unsigned)(b / (YGO_W * YGO_H)));
        }
        else if (!strcmp(e->cmd, "quit")) { ylog("script quit after %u presented frames", g_frames); det_trace_flush(); fflush(NULL); host_exit(0); }
    }
}
int host_audio_space(void) { return YGO_AUDIO_FRAMES - (int)(g_shm->au_write - g_shm->au_read); }
void host_audio_write(const int16_t *st, int frames) {
    for (int i = 0; i < frames; i++) {
        uint32_t w = g_shm->au_write % YGO_AUDIO_FRAMES;
        g_shm->audio[w * 2] = st[i * 2]; g_shm->audio[w * 2 + 1] = st[i * 2 + 1];
        g_shm->au_write++;
    }
}
int host_should_quit(void) { return 0; }
