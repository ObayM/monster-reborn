#include "../decomp.h"

static uint64_t pair_45c140(uint32_t x, uint32_t y) { return (uint64_t)y << 32 | x; }

/* selects a two-word value from the global tables and returns it in EDX:EAX */
GAME_FN(0x45c140, CDECLCALL, uint64_t, sub_45c140, (uint32_t p1, uint32_t p2, uint32_t p3)) {
    uint32_t g = GAME_VAR(uint32_t, 0xa54e5c);
    uint32_t idx = (p1 == ((~g) & 1u)) ? 1u : 0u;
    uint32_t lo, hi;

    switch (p2) {
    case 0x0b:
        if ((int32_t)p3 < (int32_t)FIELD(uint32_t, (void *)0x5f32c8, p1 * 4)) {
            uint32_t base = FIELD(uint32_t, (void *)0x5f32ac, p1 * 16);
            lo = FIELD(uint32_t, (void *)(uintptr_t)base, p3 * 8);
            hi = FIELD(uint32_t, (void *)(uintptr_t)base, p3 * 8 + 4);
        } else {
            lo = FIELD(uint32_t, (void *)0x5db608, idx * 8);
            hi = FIELD(uint32_t, (void *)0x5db608, idx * 8 + 4);
        }
        break;

    case 0x0c:
        if (p3 == 0) {
            return CALL_CDECL64(0x45c280, p1, p2, 0);
        }
        lo = FIELD(uint32_t, (void *)0x5db5d0, idx * 8);
        hi = FIELD(uint32_t, (void *)0x5db5d0, idx * 8 + 4);
        {
            uint32_t v = FIELD(uint32_t, (void *)0x5f32e8, p1 * 4);
            if (p1 == (g & 1u)) lo -= v; else lo += v;
            hi -= v;
        }
        break;

    case 0x0d:
        if (p3 != 0) {
            return CALL_CDECL64(0x45c280, p1, p2, p3);
        }
        lo = FIELD(uint32_t, (void *)0x5db5b0, idx * 8);
        hi = FIELD(uint32_t, (void *)0x5db5b0, idx * 8 + 4);
        {
            uint32_t v = FIELD(uint32_t, (void *)0x5f32d8, p1 * 4);
            if (p1 == (g & 1u)) lo += v; else lo -= v;
            hi -= v;
        }
        break;

    case 0x0e:
        if (p3 == 0) {
            return CALL_CDECL64(0x45c280, p1, p2, 0);
        }
        lo = FIELD(uint32_t, (void *)0x5db5c0, idx * 8);
        hi = FIELD(uint32_t, (void *)0x5db5c0, idx * 8 + 4);
        {
            uint32_t v = FIELD(uint32_t, (void *)0x5f32e0, p1 * 4);
            if (p1 == (g & 1u)) lo += v; else lo -= v;
            hi -= v;
        }
        break;

    default:
        return CALL_CDECL64(0x45c280, p1, p2, p3);
    }

    return pair_45c140(lo, hi);
}
