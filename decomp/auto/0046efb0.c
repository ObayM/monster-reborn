#include "../decomp.h"

/* constructs a large subobject tree and initializes its vtables and reference-counted strings */
GAME_FN(0x46efb0, THISCALL, uint32_t, sub_46efb0, (uint8_t *self)) {
    CALL(RefString_Release, self + 0x3dc, 1);
    *(uint32_t *)(self + 0x360) = 0x5da4b0;
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), self + 0x360, 0x7fffffff);
    CALL(Vec_ClearOwned, self + 0x3bc);
    CALL(OwnVec_Clear, self + 0x3bc);
    CALL(sub_549630, self + 0x360);

    *(uint32_t *)(self + 0x2fc) = 0x5daa98;
    *(uint32_t *)(self + 0x300) = 0x5daa58;
    CALL(SharedRef_Release_448db0, self + 0x300);
    *(uint32_t *)(self + 0x300) = 0x5da448;
    CALL(sub_4a9db0, self + 0x27c);

    {
        uint32_t ref = *(uint32_t *)(self + 0x270);
        if (ref != 0) {
            uint8_t *p = (uint8_t *)(ref - 1);
            uint8_t v = *p;
            if (v == 0 || v == 0xff) {
                CALL(sub_54a2d0, p);
            } else {
                *p = (uint8_t)(v - 1);
            }
        }
    }

    *(uint32_t *)(self + 0x270) = 0;
    *(uint32_t *)(self + 0x274) = 0;
    *(uint32_t *)(self + 0x278) = 0;
    *(uint32_t *)(self + 0x1f0) = 0x5da4b0;
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), self + 0x1f0, 0x7fffffff);
    CALL(Vec_ClearOwned, self + 0x24c);
    CALL(OwnVec_Clear, self + 0x24c);
    CALL(sub_549630, self + 0x1f0);

    *(uint32_t *)(self + 0x0) = 0x5da88c;
    *(uint32_t *)(self + 0xdc) = 0x5da90c;
    CALL(StrPair_Destroy, self + 0x15c);
    CALL(sub_4a9db0, self + 0xdc);

    CALL(SharedRef_Dtor_41cc90, self + 0xcc);
    *(uint32_t *)(self + 0xc8) = 0x5da8dc;

    *(uint32_t *)(self + 0xb8) = 0x5da904;
    CALL(SharedRef_Release, self + 0xb8);
    *(uint32_t *)(self + 0xb8) = 0x5da448;
    CALL(RefString_Release, self + 0xa8, 1);
    CALL(RefString_Release, self + 0x98, 1);

    CALL(sub_40eb30, self + 0x1c);
    CALL(sub_4187f0, self + 0x18);
    return CALL(sub_45cfe0, self);
}
