/* Shared definitions for the Win32 shim layer that hosts the original game code. */
#pragma once
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "gcall.h"

#define WINAPI __attribute__((stdcall))
#define CDECL  __attribute__((cdecl))

typedef uint32_t DWORD, UINT, ULONG, LCID, HRESULT_U;
typedef int32_t LONG, BOOL, INT, HRESULT;
typedef uint16_t WORD, WCHAR, USHORT;
typedef uint8_t BYTE;
typedef void *HANDLE, *HWND, *HDC, *HMODULE, *HINSTANCE, *HGDIOBJ, *HFONT, *HBITMAP, *HMENU, *HICON, *HCURSOR, *HKEY, *HGLOBAL, *HLOCAL, *HRSRC;
typedef uintptr_t WPARAM, UINT_PTR;
typedef intptr_t LPARAM, LRESULT;
typedef LRESULT (WINAPI *WNDPROC)(HWND, UINT, WPARAM, LPARAM);

#define SCREEN_W 800
#define SCREEN_H 600

#define TRUE 1
#define FALSE 0
#define S_OK 0
#define E_FAIL ((HRESULT)0x80004005)
#define E_NOINTERFACE ((HRESULT)0x80004002)
#define E_NOTIMPL ((HRESULT)0x80004001)
#define REGDB_E_CLASSNOTREG ((HRESULT)0x80040154)
#define INVALID_HANDLE_VALUE ((HANDLE)(intptr_t)-1)

typedef struct { LONG left, top, right, bottom; } RECT;
typedef struct { LONG x, y; } POINT;
typedef struct { LONG cx, cy; } SIZE;
typedef struct { HWND hwnd; UINT message; WPARAM wParam; LPARAM lParam; DWORD time; POINT pt; } MSG;
typedef struct { DWORD Data1; WORD Data2, Data3; BYTE Data4[8]; } GUID;

/* ---- export registry: every shim registers itself into a linker section ---- */
struct win_export { const char *dll; const char *name; void *fn; };
#define WIN_EXPORT_REG(dll, name) \
    static const struct win_export __exp_##name __attribute__((used, section("win_exports"), aligned(4))) = { dll, #name, (void *)w_##name }
/* Declare + register a stdcall API implemented as w_<name>. */
#define WAPI(dll, ret, name, args) \
    static ret WINAPI w_##name args; WIN_EXPORT_REG(dll, name); HOST_SIG(w_##name, CONV_STD, ret, args); static ret WINAPI w_##name args
/* Same for cdecl varargs APIs (wsprintfA). */
#define WAPI_CDECL(dll, ret, name, args) \
    static ret CDECL w_##name args; WIN_EXPORT_REG(dll, name); HOST_SIG(w_##name, CONV_CDECL, ret, args); static ret CDECL w_##name args
/* a COM method (stdcall, this first) */
#define COMFN(ret, name, args) \
    static ret WINAPI name args; HOST_SIG(name, CONV_STD, ret, args); static ret WINAPI name args

void *win_find_export(const char *dll, const char *name);

/* ---- logging ---- */
extern int g_trace;
void ylog(const char *fmt, ...) __attribute__((format(printf, 1, 2)));
_Noreturn void yfatal(const char *fmt, ...) __attribute__((format(printf, 1, 2)));
#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#define host_exit(c) (emscripten_force_exit(c), _exit(c))   /* plain _exit leaves the other threads running */
#else
#define host_exit(c) _exit(c)
#endif
#define TRACE(...) do { if (g_trace) ylog(__VA_ARGS__); } while (0)
#define STUB(...) ylog("stub: " __VA_ARGS__)

/* ---- handles ---- */
enum htype { H_FREE = 0, H_FILE, H_EVENT, H_MUTEX, H_THREAD, H_FIND, H_PROCESS, H_HEAP };
struct hobj { enum htype type; void *data; };
HANDLE handle_new(enum htype type, void *data);
struct hobj *handle_get(HANDLE h, enum htype type);
void handle_free(HANDLE h);

/* ---- threads / TEB ---- */
typedef struct teb {
    void *seh;            /* 0x00 ExceptionList */
    void *stack_base;     /* 0x04 */
    void *stack_limit;    /* 0x08 */
    void *subsystem_tib;  /* 0x0c */
    void *fiber;          /* 0x10 */
    void *arbitrary;      /* 0x14 */
    struct teb *self;     /* 0x18 */
    void *env;            /* 0x1c */
    DWORD pid;            /* 0x20 */
    DWORD tid;            /* 0x24 */
    void *rpc;            /* 0x28 */
    void *tls_ptr;        /* 0x2c */
    void *peb;            /* 0x30 */
    DWORD last_error;     /* 0x34 */
    BYTE pad[0xe10 - 0x38];
    void *tls_slots[64];  /* 0xe10 */
    BYTE pad2[0x1fe8 - 0xf10];
    uint32_t unwound;     /* 0x1fe8 where the last caught exception unwound to: host frames below it are dead */
    uint32_t hook_depth;  /* 0x1fec set by a hook thunk: how far below the entry esp the original's callees ran */
    uint32_t host_sp;     /* 0x1ff0 where host code runs when the game calls in (native) */
    uint32_t guest_sp;    /* 0x1ff4 where callbacks into the game push their frames (native) */
    uint32_t tramp_fn;    /* 0x1ff8 */
    uint32_t tramp_ret;
} TEB;
TEB *teb_create(void *slot, int det_idx);   /* the TEB sits right above the slot's game stack */
extern _Thread_local TEB *t_teb;
static inline TEB *cur_teb(void) { return t_teb; }
void set_last_error(DWORD e);

/* ---- paths ---- */
extern char g_game_dir[1024];
int path_to_host(const char *winpath, char *out, size_t outsz, int for_create);

/* ---- strings ---- */
int mb_to_wide(const char *s, int slen, WCHAR *out, int outlen);
int wide_to_mb(const WCHAR *s, int slen, char *out, int outlen);
size_t wstrlen(const WCHAR *s);

/* ---- window/message (user32.c) ---- */
void post_message(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp);
extern HWND g_main_hwnd;

/* ---- host (frontend IPC / headless) ---- */
void host_init(void);
void host_present_xrgb(const uint32_t *pixels, int w, int h, int stride_px);
void host_pump_input(void);   /* converts host input to window messages */
void host_audio_write(const int16_t *stereo, int frames);
int  host_audio_space(void);  /* frames free in ring */
int  host_should_quit(void);
uint32_t now_ms(void);

/* ---- game-visible allocations come from a fixed-address heap (ymalloc.c) ---- */
void *ymalloc(size_t n);
void *ymalloc_aligned(size_t n, size_t align);
void *ycalloc(size_t a, size_t b);
void *ycalloc_aligned(size_t n, size_t align);
void *yrealloc(void *p, size_t n);
void yfree(void *p);
size_t ysize(void *p);
void ymalloc_span(uint8_t **lo, uint8_t **hi);
void *ystack_alloc(void);   /* STACK_SLOT bytes */
void ystack_free(void *p);
#define malloc(n) ymalloc(n)
#define calloc(a, b) ycalloc(a, b)
#define realloc(p, n) yrealloc(p, n)
#define free(p) yfree(p)

/* ---- deterministic mode (det.c) ---- */
extern int g_det;
void det_init(void);
void det_forked(void);
uint32_t det_now_ms(void);
int det_wait(int (*ready)(void *), void *arg, DWORD ms);
void det_sleep(DWORD ms);
void det_idle(void);
void det_time_query(void);
void det_yield(void);
int det_thread_new(int suspended);
void det_thread_enter(int i);
void det_thread_resume(int i);
void det_thread_exit(void);
int det_current(void);
void det_set_audio_tick(void (*fn)(int frames));
void det_audio_hash(const int16_t *stereo, int frames);
void det_trace_init(void);
int det_trace_data(int i, const void **p, size_t *n);
void det_trace_off(void);
extern int g_checking;         /* YGO_CHECK (check.c) */
void check_init(void);
void check_done(void); uint32_t check_wrap(uint32_t thunk); void check_call(uint32_t fn, int pops);
void det_trace_add_data(const void *p, size_t n);
void det_trace_present(const uint32_t *px, size_t npx);
void det_trace_flush(void);   /* also writes coverage */
void hooks_apply(void);
void rival_init(void);
void dplay_poll(void);
void duel_test(void);
extern RECT g_repaint, g_others[3];
int rival_patches(uint32_t addr);
void *hook_fn(uint32_t addr);   /* the decompiled function installed at addr, or NULL */
void coverage_init(void);
void coverage_dump(void);
void sample_init(void);
/* fixed guest layout, same natively and in the web build (whose own memory starts at 0x10000000):
 * image 0x400000, thunks, heap, then thread stacks. Each stack slot keeps its top part for the host. */
#define THUNK_BASE 0x00b00000u
#define THUNK_SIZE 16
#define THUNK_MAX 16384
/* the trap thunk stays at index 4095: game stacks hold its address as a return address. Hooks go above it. */
#define THUNK_TRAP_IDX 4095
#define HEAP_BASE 0x01000000u
#define HEAP_SIZE 0x0b000000u
#define STACK_BASE 0x0c000000u
#define STACK_SLOT (4u << 20)
#define STACK_SLOTS 16
#define GUEST_STACK_TOP(slot) ((uint8_t *)(slot) + (2u << 20))
#define HOST_STACK_LO(slot) (GUEST_STACK_TOP(slot) + sizeof(TEB))
#define RET64 2   /* thunk.isvoid of a function that returns uint64_t */
struct thunk { void *fn; const char *name; int8_t nargs; uint8_t isvoid, conv; uint32_t depth; uint64_t narrow; };
extern struct thunk g_thunks[THUNK_MAX];
extern int g_nthunks;
uint32_t thunk_of(void *fn, const char *name);
void **guest_vtbl(void **host, int n);
#define GVTBL(v) guest_vtbl((void **)(v), sizeof(v) / sizeof *(v))
void thunks_init(void);
extern int g_interp;   /* game code runs in the x86 interpreter (x86.c) */
uint64_t interp_call(uint32_t fn, int conv, int n, const uint32_t *args);
void interp_patch_thunk(uint8_t *p, uint32_t idx);
void interp_init(void);
void interp_ready(void);   /* after hooks_apply */
uint32_t interp_esp(void);
void interp_patch_area(uint32_t lo, uint32_t n);
uint32_t interp_args(void);
void interp_shift(int by);
void interp_profile_dump(void);
void thunk_sig(void *fn, int *nargs, int *isvoid, int *conv); uint32_t thunk_retmask(const void *fn);
uint32_t hook_stub(void *fn, const char *name, uint32_t depth);
uint32_t x86_frame_depth(uint32_t addr);

#define DET_TID(i) (0x100u + 4u * (i))
#define DET_PID 0x6d0u
