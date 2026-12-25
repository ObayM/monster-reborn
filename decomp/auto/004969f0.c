#include "../decomp.h"

/* destructor-like reset of a flag-and-payload holder: releases the payload via vtable slot 0xe8 if flagged, resets vtable */
GAME_FN(0x4969f0, THISCALL, uint8_t, CanvasRef_Destruct, (uint32_t *self)) {
    uint8_t flag;
    uint32_t *obj;

    FIELD(uint32_t, self, 0) = ADDR(CanvasRef_Vtable);
    flag = FIELD(uint8_t, self, 4);
    FIELD(uint8_t, self, 4) = 0;
    if (flag == 0) {
        FIELD(uint32_t, self, 8) = 0;
    } else {
        obj = FIELD(uint32_t *, self, 8);
        FIELD(uint32_t, self, 8) = 0;
        if (obj != NULL) {
            CALL_THIS(FIELD(uint32_t, (uint32_t *)obj[0], 0xe8), obj, 1);
        }
    }
    flag = FIELD(uint8_t, self, 4);
    if (flag != 0) {
        obj = FIELD(uint32_t *, self, 8);
        if (obj != NULL) {
            CALL_THIS(FIELD(uint32_t, (uint32_t *)obj[0], 0xe8), obj, 1);
        }
    }
    FIELD(uint32_t, self, 0) = ADDR(Drawable_Vtable);
    return 0;
}
