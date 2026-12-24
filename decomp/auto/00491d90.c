#include "../decomp.h"

/* adjusted-this handler that probes object state and dispatches callbacks */
GAME_FN(0x491d90, THISCALL, uint32_t, sub_491d90, (uint32_t self, uint32_t arg1, uint32_t arg2))
{
    uint32_t vtbl;
    uint32_t r;
    uint32_t p10;
    uint32_t p18;
    uint32_t p20;

    self -= *(uint32_t *)(uintptr_t)(self - 4);

    p10 = *(uint32_t *)(uintptr_t)(self - 0x10);
    vtbl = *(uint32_t *)(uintptr_t)p10;
    CALL_THIS(*(uint32_t *)(uintptr_t)(vtbl + 0x0c), vtbl, p10, arg2, arg1, 0);

    p18 = *(uint32_t *)(uintptr_t)(self - 0x18);
    vtbl = *(uint32_t *)(uintptr_t)p18;
    r = CALL_STD(*(uint32_t *)(uintptr_t)(vtbl + 0x18), p18, 0, 0, 0, 0);

    if (r == 0x40003) {
        if (*(uint8_t *)(uintptr_t)(self - 8) != 0) {
            p20 = *(uint32_t *)(uintptr_t)(self - 0x20);
            vtbl = *(uint32_t *)(uintptr_t)p20;
            CALL_THIS(*(uint32_t *)(uintptr_t)(vtbl + 0x28), vtbl, p20, 0, 0);

            uint32_t p3c = *(uint32_t *)(uintptr_t)(self - 0x3c);
            uint32_t base = *(uint32_t *)(uintptr_t)(p3c + 4);
            uint32_t obj = base + self - 0x3c;
            vtbl = *(uint32_t *)(uintptr_t)obj;
            return CALL_THIS(*(uint32_t *)(uintptr_t)(vtbl + 0x0c), obj, arg1, arg2);
        }
    } else if ((int32_t)r >= 0) {
        p10 = *(uint32_t *)(uintptr_t)(self - 0x10);
        vtbl = *(uint32_t *)(uintptr_t)p10;
        uint8_t *slot = (uint8_t *)guest_frame() + 0x4;
        CALL_THIS(*(uint32_t *)(uintptr_t)(vtbl + 0x10), vtbl, p10, 0, 0, (uint32_t)(uintptr_t)slot);
        return *(uint32_t *)(uintptr_t)slot;
    } else {
        p20 = *(uint32_t *)(uintptr_t)(self - 0x20);
        vtbl = *(uint32_t *)(uintptr_t)p20;
        CALL_STD(*(uint32_t *)(uintptr_t)(vtbl + 0x1c), p20, 0);
    }

    return 0;
}
