/* Calls between host code and game code, shared by the shims and the decomp. */
#pragma once
#include <stdint.h>

/* signatures of everything the game may call, so the interpreter knows how to pass arguments */
struct host_sig { const void *fn; int conv; const char *ret, *args; };
#define HOST_SIG(fn, conv, ret, args) \
    static const struct host_sig __sig_##fn __attribute__((used, section("host_sigs"), aligned(4))) = { (const void *)fn, conv, #ret, #args }

/* ---- calls from host code into game code (callbacks, thread entry points) ---- */
enum { CONV_STD, CONV_CDECL, CONV_THIS, CONV_FAST };
#define CONV_OF_THISCALL CONV_THIS
#define CONV_OF_STDCALL CONV_STD
#define CONV_OF_FASTCALL CONV_FAST
#define CONV_OF_CDECLCALL CONV_CDECL
uint32_t guest_call(uint32_t fn, int conv, int n, const uint32_t *args);
uint64_t guest_call64(uint32_t fn, int conv, int n, const uint32_t *args);   /* edx:eax */
uint32_t guest_start(uint32_t fn, uint32_t arg, uint32_t stack_top);   /* thread/process entry */
void guest_shift(int by);   /* in a hooked C version: moves the esp its later calls start from, for calls after an extra push (-4) or a jmp (+4) */
uint32_t guest_frame(void);   /* in a hooked C version: where the original's esp would be right after its prologue */
uint32_t guest_args(void);   /* in a hooked C version: where the original's stack arguments are */
#define U32_(x) ((uint32_t)(uintptr_t)(x))
#define NARGS_(_0, _1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, N, ...) N
#define NARGS(...) NARGS_(_0, ##__VA_ARGS__, 14, 13, 12, 11, 10, 9, 8, 7, 6, 5, 4, 3, 2, 1, 0)
#define MAPU_0(...)
#define MAPU_1(a) U32_(a),
#define MAPU_2(a, ...) U32_(a), MAPU_1(__VA_ARGS__)
#define MAPU_3(a, ...) U32_(a), MAPU_2(__VA_ARGS__)
#define MAPU_4(a, ...) U32_(a), MAPU_3(__VA_ARGS__)
#define MAPU_5(a, ...) U32_(a), MAPU_4(__VA_ARGS__)
#define MAPU_6(a, ...) U32_(a), MAPU_5(__VA_ARGS__)
#define MAPU_7(a, ...) U32_(a), MAPU_6(__VA_ARGS__)
#define MAPU_8(a, ...) U32_(a), MAPU_7(__VA_ARGS__)
#define MAPU_9(a, ...) U32_(a), MAPU_8(__VA_ARGS__)
#define MAPU_10(a, ...) U32_(a), MAPU_9(__VA_ARGS__)
#define MAPU_11(a, ...) U32_(a), MAPU_10(__VA_ARGS__)
#define MAPU_12(a, ...) U32_(a), MAPU_11(__VA_ARGS__)
#define MAPU_13(a, ...) U32_(a), MAPU_12(__VA_ARGS__)
#define MAPU_14(a, ...) U32_(a), MAPU_13(__VA_ARGS__)
#define MAPU__(n, ...) MAPU_##n(__VA_ARGS__)
#define MAPU_(n, ...) MAPU__(n, __VA_ARGS__)
/* the array always ends in a spare 0, so calls without arguments work too */
#define GCALL_(call, conv, fn, ...) call(U32_(fn), conv, NARGS(__VA_ARGS__), (const uint32_t[]){ MAPU_(NARGS(__VA_ARGS__), ##__VA_ARGS__) 0 })
#define GCALL(conv, fn, ...) GCALL_(guest_call, conv, fn, ##__VA_ARGS__)
