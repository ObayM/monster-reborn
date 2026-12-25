#include "../decomp.h"

/* invokes two virtual hooks on this, updates a table slot, and returns a field from an 8-byte entry */
GAME_FN(0x480130, THISCALL, uint32_t, Pointer_GetPicture, (uint32_t self, uint32_t arg)) {
    volatile uint32_t *slot = (volatile uint32_t *)((uint8_t *)guest_frame() + 8);
    uint32_t a0 = arg;
    *slot = a0;

    uint32_t obj = FIELD(uint32_t, self, 0x50);
    uint32_t vtbl = FIELD(uint32_t, obj, 0);
    CALL_THIS(FIELD(uint32_t, vtbl, 0), obj, (uint32_t)(uintptr_t)slot);

    uint32_t v = *slot;
    uint32_t self_vtbl = FIELD(uint32_t, self, 0);
    CALL_THIS(FIELD(uint32_t, self_vtbl, 8), self, v, 0xffffffff);

    uint32_t table = FIELD(uint32_t, self, 0x28);
    uint32_t v2 = *slot;
    FIELD(uint32_t, table, v2 * 4) = 0;

    uint32_t base = FIELD(uint32_t, self, 0x60);
    uint32_t v3 = *slot;
    return FIELD(uint32_t, base, v3 * 8 + 4);
}
