/* Shared header for decompiled game code. Each function is a C version of one original function;
 * GAME_FN() defines it and registers it, so the loader can route calls to the original address here. */
#pragma once
#include <stdint.h>
#include <stddef.h>
#include "../core/gcall.h"

#define THISCALL __attribute__((thiscall))
#define STDCALL  __attribute__((stdcall))
#define FASTCALL __attribute__((fastcall))
#define CDECLCALL __attribute__((cdecl))

struct ygo_hook { uint32_t addr; void *fn; const char *name; };
#define GAME_FN(addr, conv, ret, name, args) \
    conv ret name args; HOST_SIG(name, CONV_OF_##conv, ret, args); \
    static const struct ygo_hook hook_##name __attribute__((used, section("ygo_hooks"), aligned(4))) = { addr, (void *)name, #name }; \
    conv ret name args

/* a field at a byte offset from a pointer, for structs whose layout is not worked out yet */
#define FIELD(type, p, off) (*(type *)((uint8_t *)(p) + (off)))
/* a slot of the original's own stack frame, off bytes above its esp right after the prologue. For code that
 * reads a slot it never wrote (MSVC's empty std::allocator byte): the value is whatever earlier calls left there */
#define ORIG_STACK(type, off) (*(volatile type *)(uintptr_t)(guest_frame() + (off)))
/* a global of the original program, by address */
#define GAME_VAR(type, addr) (*(type *)(uintptr_t)(addr))
/* calls to game code (original or through function pointers) must go through these, so they also
 * work when the original code runs in the interpreter */
#define CALL_THIS(fn, ...) GCALL(CONV_THIS, fn, __VA_ARGS__)
#define CALL_STD(fn, ...) GCALL(CONV_STD, fn, __VA_ARGS__)
#define CALL_CDECL(fn, ...) GCALL(CONV_CDECL, fn, __VA_ARGS__)
#define CALL_CDECL64(fn, ...) GCALL_(guest_call64, CONV_CDECL, fn, ##__VA_ARGS__)
#define CALL_FAST(fn, ...) GCALL(CONV_FAST, fn, __VA_ARGS__)
