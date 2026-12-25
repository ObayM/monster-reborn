#include "../decomp.h"

/* destructor: releases the owned object at +8, drops a shared singleton refcount, resets vtable */
GAME_FN(0x48ff10, THISCALL, void, StreamBuffer_Destruct, (uint32_t *self)) {
    uint32_t *obj;
    uint32_t al;
    uint32_t *p;

    self[0] = ADDR(StreamBuffer_Vtable);
    obj = (uint32_t *)self[2];
    if (obj != NULL) {
        CALL_STD(((uint32_t *)obj[0])[0x48 / 4], obj);
        obj = (uint32_t *)self[2];
        CALL_STD(((uint32_t *)obj[0])[0x8 / 4], obj);
        self[2] = 0;
    }
    GAME_VAR(int32_t, ADDR(DirectSound_Users)) = GAME_VAR(int32_t, ADDR(DirectSound_Users)) - 1;
    if (GAME_VAR(int32_t, ADDR(DirectSound_Users)) == 0) {
        al = DirectSound_Owned;
        DirectSound_Owned = 0;
        if (al != 0) {
            p = GAME_VAR(uint32_t *, ADDR(DirectSound_Object));
            GAME_VAR(uint32_t *, ADDR(DirectSound_Object)) = NULL;
            if (p != NULL) {
                CALL_THIS(((uint32_t *)p[0])[1], p, 1);
            }
        } else {
            GAME_VAR(uint32_t *, ADDR(DirectSound_Object)) = NULL;
        }
    }
    self[0] = ADDR(StreamBuffer_BaseVtable);
}
