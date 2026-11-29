/* Shared header for decompiled game code. Each function is a C version of one original function;
 * HOOK() registers it so the loader patches a jump over the original at startup. */
#pragma once
#include <stdint.h>
#include <stddef.h>

#define THISCALL __attribute__((thiscall))
#define STDCALL  __attribute__((stdcall))
#define FASTCALL __attribute__((fastcall))
#define CDECLCALL __attribute__((cdecl))

struct ygo_hook { uint32_t addr; void *fn; const char *name; };
#define HOOK(addr, fn) \
    static const struct ygo_hook hook_##fn __attribute__((used, section("ygo_hooks"), aligned(4))) = { addr, (void *)fn, #fn }

/* a global of the original program, by address */
#define GAME_VAR(type, addr) (*(type *)(uintptr_t)(addr))
