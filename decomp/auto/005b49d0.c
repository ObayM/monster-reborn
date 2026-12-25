#include "../decomp.h"

/* checks card/slot state and an encoded card table entry */
GAME_FN(0x5b49d0, CDECLCALL, uint32_t, sub_5b49d0, (uint8_t *p)) {
    volatile uint8_t *vp = (volatile uint8_t *)p;
    int32_t ret;
    uint32_t found;
    uint32_t r;
    uint32_t raw;
    uint32_t id;

    ret = (int32_t)CALL(FindCardSlot_569720, ((uint32_t)vp[2]) & 1u, 0x488u);
    if (ret >= 0)
        return 1;

    if (CALL(CountActiveSlots_569d50, 1u - (((uint32_t)vp[2]) & 1u)) == 0) {
        if (CALL(CountActiveSlots_569d50, ((uint32_t)vp[2]) & 1u) != 0) {
            ret = (int32_t)CALL(sub_56a320,
                1u - (((uint32_t)vp[2]) & 1u),
                0u, 0u, 1u);
            if (ret > 0)
                return 1;
        }
    }

    found = CALL(FindCardSlot_569720, ((uint32_t)vp[2]) & 1u, 0x447u);
    if ((int32_t)found >= 0) {
        uint32_t side = ((uint32_t)vp[2]) & 1u;

        r = CALL(sub_56b250, side, found);
        if ((uint16_t)r == 0xffffu)
            return 1;

        {
            uint32_t low = r & 1u;
            uint32_t high = (r >> 8) & 0xffu;
            uintptr_t addr = (uintptr_t)0x00a55d74u
                           + (uintptr_t)(high * 0x90u)
                           + (uintptr_t)(low * 0x351u * 4u);

            raw = *(uint16_t *)addr;
        }

        id = CALL(Card_GetId, raw & 0xfffu);
        id &= 0xffffu;

        if (id == 0x2fu || id == 0x23du)
            return 1;
    }

    return 0;
}
