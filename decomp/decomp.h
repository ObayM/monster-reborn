/* Shared header for decompiled game code. Each function is a C version of one original function;
 * GAME_FN() defines it and registers it, so the loader can route calls to the original address here. */
#pragma once
#include <stdint.h>
#include <stddef.h>
#include <math.h>
#include "../core/gcall.h"
#include "names.h"
#include "imports.h"

/* the FPU's own numbers. The game keeps it at double precision, so without one a double gives the same results */
#ifdef __i386__
typedef long double x87;
#else
typedef double x87;
#define cosl cos
#define sqrtl sqrt
#define atan2l atan2
#endif

#define THISCALL __attribute__((thiscall))
#define STDCALL  __attribute__((stdcall))
#define FASTCALL __attribute__((fastcall))
#define CDECLCALL __attribute__((cdecl))

struct ygo_hook { uint32_t addr; void *fn; const char *name; };
#define GAME_FN(addr, conv, ret, name, args) \
    conv ret name args; HOST_SIG(name, CONV_OF_##conv, ret, args); \
    static const struct ygo_hook hook_##name __attribute__((used, section("ygo_hooks"), aligned(4))) = { addr, (void *)name, #name }; \
    conv ret name args
/* what `delete object` calls: the destructor, and with bit 0 of flags the memory is freed too */
#define GAME_DELETE(addr, name, destruct) \
    GAME_FN(addr, THISCALL, uint32_t, name, (void *self, uint32_t flags)) { CALL(destruct, self); if (flags & 1) CALL(Mem_Free, self); return (uint32_t)self; }
/* run before main for a static object with nothing to construct or destruct, there's one for every file that includes it */
#define GAME_EMPTY_INIT(addr, name) \
    GAME_FN(addr, CDECLCALL, uint32_t, name, (void)) { if (!(StaticInit_Guard & 1)) StaticInit_Guard |= 1; return CALL(Exit_Register, AT_Static_DoNothing); }

/* a field at a byte offset from a pointer, for structs whose layout is not worked out yet */
#define FIELD(type, p, off) (*(type *)((uint8_t *)(p) + (off)))
/* a slot of the original's own stack frame, off bytes above its esp right after the prologue. For code that
 * reads a slot it never wrote (MSVC's empty std::allocator byte): the value is whatever earlier calls left there */
#define ORIG_STACK(type, off) (*(volatile type *)(uintptr_t)(guest_frame() + (off)))
/* the stack arguments from number i on, in place, for structs passed by value */
#define STACK_ARGS(type, i) ((type *)(uintptr_t)(guest_args() + 4 * (i)))
/* a global of the original program, by address */
#define GAME_VAR(type, addr) (*(type *)(uintptr_t)(addr))
/* the address of a named global. Those are variables with the type they have in names.tsv */
#define ADDR(global) ((uint32_t)(uintptr_t)&(global))
/* calls to game code (original or through function pointers) must go through these, so they also
 * work when the original code runs in the interpreter */
#define CALL(name, ...) GCALL(CC_##name, AT_##name, __VA_ARGS__)   /* a function by its name in names.h */
#define CALL64(name, ...) GCALL_(guest_call64, CC_##name, AT_##name, ##__VA_ARGS__)
/* the same for function pointers, and for the few calls that don't go by the function's own convention */
#define CALL_THIS(fn, ...) GCALL(CONV_THIS, fn, __VA_ARGS__)
#define CALL_STD(fn, ...) GCALL(CONV_STD, fn, __VA_ARGS__)
#define CALL_CDECL(fn, ...) GCALL(CONV_CDECL, fn, __VA_ARGS__)
#define CALL_CDECL64(fn, ...) GCALL_(guest_call64, CONV_CDECL, fn, ##__VA_ARGS__)
#define CALL_FAST(fn, ...) GCALL(CONV_FAST, fn, __VA_ARGS__)
/* a Windows function the game imports, called by name */
#define IMPORT(name) GAME_VAR(uint32_t, IMP_##name)
#define WIN32(name, ...) CALL_STD(IMPORT(name), ##__VA_ARGS__)
#define WIN32_CDECL(name, ...) CALL_CDECL(IMPORT(name), ##__VA_ARGS__)
/* a piece of text in the original program. The game gets its address, what it says is only there for the reader */
#define STR(addr, text) (addr)
