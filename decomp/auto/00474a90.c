#include "../decomp.h"

/* tears down the object's contained objects and releases its backing vector */
GAME_FN(0x474a90, THISCALL, uint32_t, Object_Destroy_474a90, (uint8_t *self)) {
    uint32_t eax, ecx, edx, vtable, fn;
    uint32_t begin, end, p;

    CALL(sub_4a9db0, self + 0x2c8);

    FIELD(uint32_t, self, 0x2b8) = 0x5da9f0;
    eax = FIELD(uint32_t, self, 0x2c0);
    if (eax != 0) {
        if (eax == (uint32_t)(self + 0x2b8)) {
            ecx = FIELD(uint32_t, self, 0x2bc);
            if (ecx != 0) {
                vtable = FIELD(uint32_t, (void *)(uint32_t)ecx, 0);
                fn = FIELD(uint32_t, (void *)(uint32_t)vtable, 0);
                CALL_THIS(fn, (void *)(uint32_t)ecx, 1);
            }
        } else {
            ecx = FIELD(uint32_t, self, 0x2c4);
            FIELD(uint32_t, (void *)(uint32_t)eax, 0xc) = ecx;
            edx = FIELD(uint32_t, self, 0x2c4);
            eax = FIELD(uint32_t, self, 0x2c0);
            FIELD(uint32_t, (void *)(uint32_t)edx, 0x8) = eax;
        }
        FIELD(uint32_t, self, 0x2c4) = 0;
        FIELD(uint32_t, self, 0x2c0) = 0;
    }
    FIELD(uint32_t, self, 0x2bc) = 0;
    FIELD(uint32_t, self, 0x2b8) = 0x5da448;
    FIELD(uint32_t, self, 0x2b4) = 0x5da8dc;

    CALL(VectorDtorIterator_5c3c2d, (uint32_t)(self + 0x1e8), 0xc8, 1, 0x448080);

    CALL(RefString_Release, self + 0x1d0, 1);
    FIELD(uint32_t, self, 0x154) = 0x5da4b0;
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), self + 0x154, 0x7fffffff);

    CALL(Vec_ClearOwned, self + 0x1b0);
    CALL(OwnVec_Clear, self + 0x1b0);
    CALL(sub_549630, self + 0x154);

    FIELD(uint32_t, self, 0xf0) = 0x5daa98;
    FIELD(uint32_t, self, 0xf4) = 0x5daa58;
    CALL(SharedRef_Release_448db0, self + 0xf4);
    FIELD(uint32_t, self, 0xf4) = 0x5da448;

    end = FIELD(uint32_t, self, 0xe4);
    p = FIELD(uint32_t, self, 0xe0);
    while (p != end) {
        vtable = FIELD(uint32_t, (void *)(uint32_t)p, 0);
        fn = FIELD(uint32_t, (void *)(uint32_t)vtable, 0);
        CALL_THIS(fn, (void *)(uint32_t)p, 0);
        p += 0x10;
    }

    begin = FIELD(uint32_t, self, 0xe0);
    CALL(sub_54a2d0, begin);
    FIELD(uint32_t, self, 0xe0) = 0;
    FIELD(uint32_t, self, 0xe4) = 0;
    FIELD(uint32_t, self, 0xe8) = 0;

    CALL(RefString_Release, self + 0x8c, 1);
    FIELD(uint32_t, self, 0x10) = 0x5da4b0;
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), self + 0x10, 0x7fffffff);

    CALL(Vec_ClearOwned, self + 0x6c);
    CALL(OwnVec_Clear, self + 0x6c);
    CALL(sub_549630, self + 0x10);

    return CALL(sub_45cfe0, self);
}
