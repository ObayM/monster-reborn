#include "../decomp.h"

/* destructor of a smart-pointer-like holder: releases an owned object (vtable slot 0xe8) if the owned flag is set */
GAME_FN(0x4969f0, THISCALL, uint32_t, sub_4969f0, (uint32_t *self)) {
    uint8_t flag;
    uint32_t *obj;
    uint32_t ret = 0;

    FIELD(uint32_t, self, 0) = 0x5dc4b0;
    flag = FIELD(uint8_t, self, 4);
    FIELD(uint8_t, self, 4) = 0;
    if (flag == 0) {
        FIELD(uint32_t, self, 8) = 0;
    } else {
        obj = FIELD(uint32_t *, self, 8);
        FIELD(uint32_t, self, 8) = 0;
        if (obj != NULL) {
            ret = CALL_THIS(FIELD(uint32_t, (uint32_t *)obj[0], 0xe8), obj, 1);
        }
    }
    flag = FIELD(uint8_t, self, 4);
    ret = (ret & ~0xffu) | flag;
    if (flag != 0) {
        obj = FIELD(uint32_t *, self, 8);
        if (obj != NULL) {
            ret = CALL_THIS(FIELD(uint32_t, (uint32_t *)obj[0], 0xe8), obj, 1);
        }
    }
    FIELD(uint32_t, self, 0) = 0x5dc534;
    return ret;
}
