#include "../decomp.h"

/* tears down the object's sub-objects: calls cleanup helpers, restores base vtables and releases a refcounted buffer */
GAME_FN(0x43f980, THISCALL, uint32_t, Obj_Teardown, (uint8_t *self)) {
    uint32_t p;
    uint8_t c;
    uint8_t *hdr;

    CALL(GameObj_Destructor, self + 0x120);
    CALL(GameObj_Destructor, self + 0xe8);
    CALL(RefString_Release, self + 0xd8, 1);
    FIELD(uint32_t, self, 0x5c) = 0x5da4b0;
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), self + 0x5c, 0x7fffffffu);
    CALL(Vec_ClearOwned, self + 0xb8);
    CALL(OwnVec_Clear, self + 0xb8);
    CALL(sub_549630, self + 0x5c);
    FIELD(uint32_t, self, 0x4c) = 0x5da9f0;
    CALL(SharedRef_Release, self + 0x4c);
    FIELD(uint32_t, self, 0x4c) = 0x5da448;
    FIELD(uint32_t, self, 0x48) = 0x5da8dc;

    p = FIELD(uint32_t, self, 0x38);
    if (p != 0) {
        hdr = (uint8_t *)(p - 1);
        c = *hdr;
        if (c == 0 || c == 0xff) {
            CALL(sub_54a2d0, hdr);
        } else {
            *hdr = (uint8_t)(c - 1);
        }
    }
    FIELD(uint32_t, self, 0x38) = 0;
    FIELD(uint32_t, self, 0x3c) = 0;
    FIELD(uint32_t, self, 0x40) = 0;
    FIELD(uint32_t, self, 0x00) = 0x5dac44;
    return CALL(sub_45cfe0, self);
}
