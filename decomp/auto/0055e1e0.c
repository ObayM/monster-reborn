#include "../decomp.h"

/* destructor-like teardown: resets vtable, unregisters from lookup store, releases shared ref and refcounted string */
GAME_FN(0x55e1e0, THISCALL, void, Sound_Destruct, (void *self)) {
    uint32_t loc24;
    uint32_t loc20;
    uint32_t loc14;
    uint32_t loc1c;
    uint32_t *r1, *r2;
    uint32_t a, b;
    uint32_t sub;
    uint32_t cur;

    FIELD(uint32_t, self, 0) = ADDR(Sound_Vtable);
    CALL(Sound_Unload, self);
    loc24 = (uint32_t)self;
    r1 = (uint32_t *)CALL(SoundSet_StoreUpperBound, 0xa536f8, (uint32_t)&loc1c, (uint32_t)&loc24);
    r2 = (uint32_t *)CALL(SoundSet_StoreLowerBound, 0xa536f8, (uint32_t)&loc14, (uint32_t)&loc24);
    b = *r1;
    a = *r2;
    loc20 = 0;
    CALL(SoundSet_Distance, a, b, (uint32_t)&loc20, loc14);
    {
        uint32_t loc10;
        CALL(SoundSet_EraseRange, 0xa536f8, (uint32_t)&loc10, a, b);
    }

    DirectSound_Users = DirectSound_Users - 1;
    if (DirectSound_Users == 0) {
        uint8_t flag = DirectSound_Owned;
        DirectSound_Owned = 0;
        if (flag == 0) {
            DirectSound_Object = 0;
        } else {
            uint32_t *obj = (uint32_t *)DirectSound_Object;
            DirectSound_Object = 0;
            if (obj != NULL) {
                CALL_THIS(((uint32_t *)*obj)[1], obj, 1);
            }
        }
    }

    sub = (uint32_t)self + 0x28;
    FIELD(uint32_t, sub, 0) = ADDR(SharedRef_AudioFactoryVtable);
    cur = FIELD(uint32_t, sub, 8);
    if (cur != 0) {
        if (cur == sub) {
            uint32_t *obj = (uint32_t *)FIELD(uint32_t, sub, 4);
            if (obj != NULL) {
                CALL_THIS(((uint32_t *)*obj)[0], obj, 1);
            }
        } else {
            FIELD(uint32_t, cur, 0xc) = FIELD(uint32_t, sub, 0xc);
            FIELD(uint32_t, FIELD(uint32_t, sub, 0xc), 8) = FIELD(uint32_t, sub, 8);
        }
        FIELD(uint32_t, sub, 0xc) = 0;
        FIELD(uint32_t, sub, 8) = 0;
    }
    FIELD(uint32_t, sub, 4) = 0;
    FIELD(uint32_t, sub, 0) = ADDR(SharedRef_BaseVtable);

    cur = FIELD(uint32_t, self, 0xc);
    if (cur != 0) {
        uint8_t c = FIELD(uint8_t, cur - 1, 0);
        if (c == 0 || c == 0xff) {
            CALL(Mem_Free, cur - 1);
        } else {
            FIELD(uint8_t, cur - 1, 0) = (uint8_t)(c - 1);
        }
    }
    FIELD(uint32_t, self, 0xc) = 0;
    FIELD(uint32_t, self, 0x10) = 0;
    FIELD(uint32_t, self, 0x14) = 0;
    FIELD(uint32_t, self, 0) = ADDR(MovieBase_Vtable);
}
