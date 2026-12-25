#include "../decomp.h"

/* constructor that installs multiple vtables and initializes embedded subobjects */
GAME_FN(0x43a620, THISCALL, uint32_t, sub_43a620, (uint8_t *self)) {
    uint32_t old;

    FIELD(uint32_t, self, 0x00) = 0x5dabd8u;

    CALL(RefString_Release, self + 0x2a0, 1u);
    CALL(sub_40eb30, self + 0x224);

    FIELD(uint32_t, self, 0x1c0) = 0x5daa98u;
    FIELD(uint32_t, self, 0x1c4) = 0x5daa58u;
    CALL(SharedRef_Release_448db0, self + 0x1c4);
    FIELD(uint32_t, self, 0x1c4) = 0x5da448u;

    old = FIELD(uint32_t, self, 0x1ac);
    CALL(sub_54a2d0, old);
    FIELD(uint32_t, self, 0x1ac) = 0;
    FIELD(uint32_t, self, 0x1b0) = 0;
    FIELD(uint32_t, self, 0x1b4) = 0;

    CALL(VectorDtorIterator_5c3c2d, (uint32_t)(self + 0x158), 0x10u, 5u, AT_SharedRef_Dtor_40c330);

    CALL(RefString_Release, self + 0x148, 1u);
    FIELD(uint32_t, self, 0xcc) = 0x5da4b0u;
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), self + 0xcc, 0x7fffffffu);
    CALL(Vec_ClearOwned, self + 0x128);
    CALL(OwnVec_Clear, self + 0x128);
    CALL(sub_549630, self + 0xcc);

    CALL(RefString_Release, self + 0xbc, 1u);
    FIELD(uint32_t, self, 0x40) = 0x5da4b0u;
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), self + 0x40, 0x7fffffffu);
    CALL(Vec_ClearOwned, self + 0x9c);
    CALL(OwnVec_Clear, self + 0x9c);
    CALL(sub_549630, self + 0x40);

    FIELD(uint32_t, self, 0x00) = 0x5dac44u;
    return CALL(sub_45cfe0, self);
}
