#include "../decomp.h"

/* clears an 8-byte slot in an object's array and destroys the referenced object */
GAME_FN(0x5602f0, THISCALL, uint32_t, SlotArray_Clear_5602f0, (uint8_t *self, uint32_t index)) {
    uint8_t *slot = *(uint8_t **)(self + 0x60) + index * 8;
    uint8_t active = slot[0];

    slot[0] = 0;
    if (active == 0) {
        *(uint32_t *)(slot + 4) = 0;
        return 0;
    }

    uint32_t obj = *(uint32_t *)(slot + 4);
    *(uint32_t *)(slot + 4) = 0;
    if (obj != 0) {
        uint32_t *objp = (uint32_t *)obj;
        uint32_t *vtbl = (uint32_t *)*objp;
        CALL_THIS(vtbl[0], objp, 1);
        return 0;
    }
    return 0;
}
