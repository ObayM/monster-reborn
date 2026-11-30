#include "../decomp.h"

/* destructor: releases the owned object at +8, drops a shared singleton refcount, resets vtable */
GAME_FN(0x48ff10, THISCALL, void, sub_48ff10, (uint32_t *self)) {
    uint32_t *obj;
    uint32_t al;
    uint32_t *p;

    self[0] = 0x5dbe00;
    obj = (uint32_t *)self[2];
    if (obj != NULL) {
        CALL_STD(((uint32_t *)obj[0])[0x48 / 4], obj);
        obj = (uint32_t *)self[2];
        CALL_STD(((uint32_t *)obj[0])[0x8 / 4], obj);
        self[2] = 0;
    }
    GAME_VAR(int32_t, 0x5f6d68) = GAME_VAR(int32_t, 0x5f6d68) - 1;
    if (GAME_VAR(int32_t, 0x5f6d68) == 0) {
        al = GAME_VAR(uint8_t, 0x5f6d60);
        GAME_VAR(uint8_t, 0x5f6d60) = 0;
        if (al != 0) {
            p = GAME_VAR(uint32_t *, 0x5f6d64);
            GAME_VAR(uint32_t *, 0x5f6d64) = NULL;
            if (p != NULL) {
                CALL_THIS(((uint32_t *)p[0])[1], p, 1);
            }
        } else {
            GAME_VAR(uint32_t *, 0x5f6d64) = NULL;
        }
    }
    self[0] = 0x5dbe20;
}
