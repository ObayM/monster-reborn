#include "../decomp.h"

/* clears an entry and notifies helper objects when a global gate is clear */
GAME_FN(0x48d870, THISCALL, uint32_t, sub_48d870, (uint8_t *self, uint32_t arg))
{
    uint32_t count = FIELD(uint32_t, self, 0x14);
    if (count == 0) {
        return count;
    }
    uint8_t *gp = (uint8_t *)(uintptr_t)GAME_VAR(uint32_t, 0x5f3400);
    if (gp[4] != 0 || FIELD(uint32_t, gp, 0xc) != 0) {
        return count;
    }

    uint32_t *slot = (uint32_t *)((uint8_t *)guest_frame() + 4);
    *slot = count - 1;

    uint32_t obj = FIELD(uint32_t, self, 0x70);
    uint32_t ovt = FIELD(uint32_t, (uint8_t *)(uintptr_t)obj, 0);
    CALL_THIS(FIELD(uint32_t, (uint8_t *)(uintptr_t)ovt, 0), (void *)(uintptr_t)obj, slot);

    uint32_t v = *slot;
    uint32_t vtbl = FIELD(uint32_t, self, 0x20);
    CALL_THIS(FIELD(uint32_t, (uint8_t *)(uintptr_t)vtbl, 8), (void *)(self + 0x20), v, 0xffffffffu);

    uint32_t base = FIELD(uint32_t, self, 0x48);
    uint32_t idx = *slot;
    FIELD(uint32_t, (uint8_t *)(uintptr_t)base, idx * 4) = 0;

    uint32_t arr = FIELD(uint32_t, self, 0x80);
    uint32_t idx2 = *slot;
    uint32_t w = FIELD(uint32_t, (uint8_t *)(uintptr_t)arr, idx2 * 8 + 4);

    uint32_t avt = FIELD(uint32_t, (uint8_t *)(uintptr_t)arg, 0);
    return CALL_THIS(FIELD(uint32_t, (uint8_t *)(uintptr_t)avt, 0xc), (void *)(uintptr_t)arg,
                     w, 0, 0, 0, 0, 0);
}
