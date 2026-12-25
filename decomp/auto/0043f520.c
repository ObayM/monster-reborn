#include "../decomp.h"

/* constructor: initializes the sub-objects/vtables and a refcounted string member at fixed offsets of `this` */
GAME_FN(0x43f520, THISCALL, uint32_t, Obj_Construct_43f520, (uint8_t *self)) {
    uint32_t p;
    uint8_t *base;
    uint8_t rc;

    CALL(GameObj_Destructor, self + 0xe8);
    CALL(RefString_Release, self + 0xd8, 1);
    FIELD(uint32_t, self, 0x5c) = 0x5da4b0;
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), self + 0x5c, 0x7fffffff);
    CALL(Vec_ClearOwned, self + 0xb8);
    CALL(OwnVec_Clear, self + 0xb8);
    CALL(sub_549630, self + 0x5c);
    FIELD(uint32_t, self, 0x4c) = 0x5da9f0;
    CALL(SharedRef_Release, self + 0x4c);
    FIELD(uint32_t, self, 0x4c) = 0x5da448;
    FIELD(uint32_t, self, 0x48) = 0x5da8dc;
    p = FIELD(uint32_t, self, 0x38);
    if (p != 0) {
        base = (uint8_t *)(p - 1);
        rc = *base;
        if (rc == 0 || rc == 0xff) {
            CALL(sub_54a2d0, base);
        } else {
            *base = (uint8_t)(rc - 1);
        }
    }
    FIELD(uint32_t, self, 0x38) = 0;
    FIELD(uint32_t, self, 0x3c) = 0;
    FIELD(uint32_t, self, 0x40) = 0;
    FIELD(uint32_t, self, 0) = 0x5dac44;
    return CALL(sub_45cfe0, self);
}
