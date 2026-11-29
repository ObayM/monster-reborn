/* Native launcher/frontend: owns the window, audio device and input (SDL2, 64-bit) and runs the
 * 32-bit game core as a child process, exchanging frames/audio/input over shared memory. */
#define _GNU_SOURCE
#include <SDL2/SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <signal.h>
#include <limits.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include "../common/shm.h"

/* the 32-bit core is embedded in this executable so the game ships as one file */
__asm__(".section .rodata\n.balign 16\n.global core_blob\ncore_blob:\n.incbin \"" CORE_PATH "\"\n.global core_blob_end\ncore_blob_end:\n.previous");
extern const unsigned char core_blob[], core_blob_end[];

static struct ygo_shm *shm;
static pid_t child = -1;

static void push_event(uint32_t type, int a, int b, int c) {
    uint32_t used = shm->in_tail - shm->in_head;
    if (used >= YGO_IN_EVENTS || (type == YEV_MOUSE_MOVE && used >= YGO_IN_EVENTS - 64)) return; /* motion yields first */
    struct ygo_event *e = &shm->in[shm->in_tail % YGO_IN_EVENTS];
    e->type = type; e->a = a; e->b = b; e->c = c;
    __sync_fetch_and_add(&shm->in_tail, 1);
}
static int sdl_to_vk(SDL_Keycode k) {
    if (k >= SDLK_a && k <= SDLK_z) return 'A' + (k - SDLK_a);
    if (k >= SDLK_0 && k <= SDLK_9) return '0' + (k - SDLK_0);
    if (k >= SDLK_F1 && k <= SDLK_F12) return 0x70 + (k - SDLK_F1);
    if (k >= SDLK_KP_1 && k <= SDLK_KP_9) return 0x61 + (k - SDLK_KP_1);
    switch (k) {
    case SDLK_RETURN: case SDLK_KP_ENTER: return 0x0d; case SDLK_ESCAPE: return 0x1b; case SDLK_SPACE: return 0x20;
    case SDLK_BACKSPACE: return 0x08; case SDLK_TAB: return 0x09; case SDLK_LEFT: return 0x25; case SDLK_UP: return 0x26;
    case SDLK_RIGHT: return 0x27; case SDLK_DOWN: return 0x28; case SDLK_LSHIFT: case SDLK_RSHIFT: return 0x10;
    case SDLK_LCTRL: case SDLK_RCTRL: return 0x11; case SDLK_LALT: case SDLK_RALT: return 0x12; case SDLK_DELETE: return 0x2e;
    case SDLK_INSERT: return 0x2d; case SDLK_HOME: return 0x24; case SDLK_END: return 0x23; case SDLK_PAGEUP: return 0x21;
    case SDLK_PAGEDOWN: return 0x22; case SDLK_KP_0: return 0x60; case SDLK_MINUS: return 0xbd; case SDLK_PERIOD: return 0xbe;
    case SDLK_COMMA: return 0xbc; case SDLK_EQUALS: return 0xbb;
    }
    return 0;
}
static void audio_cb(void *ud, Uint8 *stream, int len) {
    int16_t *out = (int16_t *)stream; int frames = len / 4;
    uint32_t avail = shm->au_write - shm->au_read;
    /* keep at most ~90 ms queued so sound stays in step with the picture */
    if (avail > 4096) { shm->au_read = shm->au_write - 2048; avail = 2048; }
    for (int i = 0; i < frames; i++) {
        if (avail) { uint32_t r = shm->au_read % YGO_AUDIO_FRAMES; out[i * 2] = shm->audio[r * 2]; out[i * 2 + 1] = shm->audio[r * 2 + 1]; shm->au_read++; avail--; }
        else { out[i * 2] = out[i * 2 + 1] = 0; }
    }
}
static int has_game(const char *dir) { char p[PATH_MAX]; snprintf(p, sizeof p, "%s/Mege.dat", dir); return access(p, R_OK) == 0; }
static int find_game_dir(const char *arg, char *out) {
    char exe[PATH_MAX] = ""; ssize_t n = readlink("/proc/self/exe", exe, sizeof exe - 1);
    if (n > 0) { exe[n] = 0; char *s = strrchr(exe, '/'); if (s) *s = 0; }
    const char *home = getenv("HOME"); char c[6][PATH_MAX]; int nc = 0;
    if (arg) snprintf(c[nc++], PATH_MAX, "%s", arg);
    if (getenv("YGO_GAME_DIR")) snprintf(c[nc++], PATH_MAX, "%s", getenv("YGO_GAME_DIR"));
    snprintf(c[nc++], PATH_MAX, "%s/game", exe); snprintf(c[nc++], PATH_MAX, "%s", exe); snprintf(c[nc++], PATH_MAX, ".");
    if (home) snprintf(c[nc++], PATH_MAX, "%s/.local/share/yugioh-legend-reborn", home);
    for (int i = 0; i < nc; i++) if (has_game(c[i])) { if (!realpath(c[i], out)) continue; return 1; }
    return 0;
}
static void start_core(const char *game_dir, int shm_fd, int argc, char **argv) {
    size_t size = core_blob_end - core_blob, off = 0;
    int cfd = memfd_create("ygocore", 0);
    char fallback[PATH_MAX] = "";
    if (cfd < 0) { /* very old kernel: use a private temp file instead */
        const char *rt = getenv("XDG_RUNTIME_DIR"); snprintf(fallback, sizeof fallback, "%s/ygocore-XXXXXX", rt ? rt : "/tmp");
        cfd = mkstemp(fallback); if (cfd < 0) { perror("cannot create the game core"); exit(1); }
        fchmod(cfd, 0700);
    }
    while (off < size) { ssize_t w = write(cfd, core_blob + off, size - off); if (w <= 0) { perror("write core"); exit(1); } off += w; }
    child = fork();
    if (child == 0) {
        char fdstr[16]; snprintf(fdstr, sizeof fdstr, "%d", shm_fd); setenv("YGO_SHM_FD", fdstr, 1);
        if (!getenv("YGO_TRACE")) { /* keep the last session's messages for troubleshooting */
            char lp[PATH_MAX]; snprintf(lp, sizeof lp, "%s/last-run.log", game_dir);
            int lfd = open(lp, O_WRONLY | O_CREAT | O_TRUNC, 0644); if (lfd >= 0) { dup2(lfd, 2); close(lfd); }
        }
        char *args[40]; int n = 0; args[n++] = "ygocore"; args[n++] = (char *)game_dir;
        if (argc > 0) { args[n++] = "--"; for (int i = 0; i < argc && n < 39; i++) args[n++] = argv[i]; }
        args[n] = NULL;
        if (fallback[0]) { close(cfd); execv(fallback, args); }
        else {
            fexecve(cfd, args, environ);
            /* some systems forbid running programs from memory: retry from a private temp file */
            const char *rt = getenv("XDG_RUNTIME_DIR"); char tp[PATH_MAX]; snprintf(tp, sizeof tp, "%s/ygocore-XXXXXX", rt ? rt : "/tmp");
            int tfd = mkstemp(tp);
            if (tfd >= 0) { size_t o = 0; while (o < size) { ssize_t w = write(tfd, core_blob + o, size - o); if (w <= 0) break; o += w; } fchmod(tfd, 0700); close(tfd); execv(tp, args); }
        }
        perror("cannot start the 32-bit game core (does this kernel allow 32-bit programs?)");
        _exit(127);
    }
    close(cfd);
    if (fallback[0]) { usleep(300000); unlink(fallback); }
}
int main(int argc, char **argv) {
    const char *dir_arg = NULL; int ga = argc; int frames_wanted = 0;
    for (int i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "--")) { ga = i + 1; break; }
        else if (!strcmp(argv[i], "--selftest") && i + 1 < argc) frames_wanted = atoi(argv[++i]);
        else if (!strcmp(argv[i], "-h") || !strcmp(argv[i], "--help")) { printf("usage: %s [game-folder] [-- game options]\n  F11 or Alt+Enter: fullscreen\n", argv[0]); return 0; }
        else if (argv[i][0] != '-') dir_arg = argv[i];
    }
    char game_dir[PATH_MAX];
    if (!find_game_dir(dir_arg, game_dir)) {
        fprintf(stderr, "Game data not found (looking for Mege.dat).\nPut the game folder next to this program as 'game', or run: %s /path/to/game-folder\n", argv[0]);
        return 1;
    }
    int fd = memfd_create("ygo-shm", 0);
    if (fd < 0 || ftruncate(fd, sizeof *shm)) { perror("shared memory"); return 1; }
    shm = mmap(NULL, sizeof *shm, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    if (shm == MAP_FAILED) { perror("mmap"); return 1; }
    shm->magic = YGO_SHM_MAGIC;

    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_EVENTS) != 0) {
        if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS) != 0) { fprintf(stderr, "SDL: %s\n", SDL_GetError()); return 1; }
        fprintf(stderr, "warning: no audio device (%s), running silent\n", SDL_GetError());
    }
    SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "linear");
    SDL_Window *win = SDL_CreateWindow("Yu-Gi-Oh! Power of Chaos - The Legend Reborn", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, YGO_W, YGO_H, SDL_WINDOW_RESIZABLE);
    if (!win) { fprintf(stderr, "SDL window: %s\n", SDL_GetError()); return 1; }
    SDL_Renderer *ren = SDL_CreateRenderer(win, -1, SDL_RENDERER_PRESENTVSYNC);
    if (!ren) ren = SDL_CreateRenderer(win, -1, SDL_RENDERER_SOFTWARE);
    if (!ren) { fprintf(stderr, "SDL renderer: %s\n", SDL_GetError()); return 1; }
    SDL_RenderSetLogicalSize(ren, YGO_W, YGO_H);
    SDL_Texture *tex = SDL_CreateTexture(ren, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, YGO_W, YGO_H);
    SDL_AudioSpec want = {0}, have; want.freq = 44100; want.format = AUDIO_S16SYS; want.channels = 2; want.samples = 1024; want.callback = audio_cb;
    SDL_AudioDeviceID dev = SDL_WasInit(SDL_INIT_AUDIO) ? SDL_OpenAudioDevice(NULL, 0, &want, &have, 0) : 0;
    if (dev) SDL_PauseAudioDevice(dev, 0);

    start_core(game_dir, fd, argc - ga, argv + ga);

    uint32_t seen = 0, shown = 0; int running = 1, fullscreen = 0, cursor_hidden = -1; Uint32 close_at = 0;
    int pending_move = 0, move_x = 0, move_y = 0;
    SDL_RendererInfo rinfo; int vsync = SDL_GetRendererInfo(ren, &rinfo) == 0 && (rinfo.flags & SDL_RENDERER_PRESENTVSYNC);
    while (running) {
        SDL_Event e;
        while (SDL_PollEvent(&e)) switch (e.type) {
        case SDL_QUIT: push_event(YEV_CLOSE, 0, 0, 0); if (!close_at) close_at = SDL_GetTicks() + 3000; break;
        case SDL_MOUSEMOTION: pending_move = 1; move_x = e.motion.x; move_y = e.motion.y; break;
        case SDL_MOUSEBUTTONDOWN: case SDL_MOUSEBUTTONUP: {
            int b = e.button.button == SDL_BUTTON_LEFT ? 0 : e.button.button == SDL_BUTTON_RIGHT ? 1 : 2;
            if (pending_move) { push_event(YEV_MOUSE_MOVE, move_x, move_y, 0); pending_move = 0; } /* keep ordering */
            push_event(YEV_MOUSE_BUTTON, b, e.type == SDL_MOUSEBUTTONDOWN, (e.button.y << 16) | (e.button.x & 0xffff)); break; }
        case SDL_KEYDOWN: case SDL_KEYUP: {
            if (e.type == SDL_KEYDOWN && !e.key.repeat && (e.key.keysym.sym == SDLK_F11 || (e.key.keysym.sym == SDLK_RETURN && (e.key.keysym.mod & KMOD_ALT)))) {
                fullscreen = !fullscreen; SDL_SetWindowFullscreen(win, fullscreen ? SDL_WINDOW_FULLSCREEN_DESKTOP : 0); break;
            }
            int vk = sdl_to_vk(e.key.keysym.sym);
            if (vk && !(e.type == SDL_KEYDOWN && e.key.repeat)) push_event(YEV_KEY, vk, e.type == SDL_KEYDOWN, 0);
            break; }
        }
        if (pending_move) { push_event(YEV_MOUSE_MOVE, move_x, move_y, 0); pending_move = 0; }
        int hide = !shm->cursor_visible;
        if (hide != cursor_hidden) { SDL_ShowCursor(hide ? SDL_DISABLE : SDL_ENABLE); cursor_hidden = hide; }
        uint32_t seq = shm->frame_seq;
        if (seq != seen) { seen = seq; SDL_UpdateTexture(tex, NULL, shm->pixels, YGO_W * 4); shown++; }
        SDL_RenderClear(ren); SDL_RenderCopy(ren, tex, NULL, NULL); SDL_RenderPresent(ren);
        int st; pid_t r = waitpid(child, &st, WNOHANG);
        if (r == child) { child = -1; running = 0; if (WIFEXITED(st) && WEXITSTATUS(st)) fprintf(stderr, "game exited with code %d\n", WEXITSTATUS(st)); else if (WIFSIGNALED(st)) fprintf(stderr, "game stopped by signal %d\n", WTERMSIG(st)); }
        if (close_at && SDL_GetTicks() > close_at) running = 0;
        if (frames_wanted && shown >= (uint32_t)frames_wanted) { printf("selftest: displayed %u frames, audio frames produced %u\n", shown, shm->au_write); running = 0; }
        SDL_Delay(vsync ? 1 : 12); /* without vsync, pace ourselves at ~80 fps */
    }
    if (child > 0) { kill(child, SIGTERM); usleep(200000); kill(child, SIGKILL); waitpid(child, NULL, 0); }
    if (dev) SDL_CloseAudioDevice(dev);
    SDL_Quit();
    return 0;
}
