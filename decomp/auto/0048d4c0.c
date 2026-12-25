#include "../decomp.h"

/* initializes an object and its embedded subobjects, wiring vtables and releasing old storage */
GAME_FN(0x48d4c0, THISCALL, uint32_t, sub_48d4c0, (uint8_t *self)) {
    uint32_t p;
    uint8_t ref;

    CALL(sub_45cfe0, (uint32_t *)(self + 0x224));

    FIELD(uint32_t, self, 0x208) = 0x5da9f0u;
    CALL(SharedRef_Release, (void *)(self + 0x208));
    FIELD(uint32_t, self, 0x208) = 0x5da448u;
    FIELD(uint32_t, self, 0x204) = 0x5da8dcu;

    CALL(RefString_Release, (uint8_t *)(self + 0x1f4), 1u);

    FIELD(uint32_t, self, 0x178) = 0x5da4b0u;
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), (uint8_t *)(self + 0x178), 0x7fffffffu);

    CALL(Vec_ClearOwned, (uint8_t *)(self + 0x1d4));
    CALL(OwnVec_Clear, (uint8_t *)(self + 0x1d4));
    CALL(sub_549630, (uint8_t *)(self + 0x178));
    CALL(sub_45cfe0, (uint32_t *)(self + 0x160));

    CALL(RefString_Release, (uint8_t *)(self + 0x150), 1u);

    FIELD(uint32_t, self, 0xd4) = 0x5da4b0u;
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), (uint8_t *)(self + 0xd4), 0x7fffffffu);

    {
        uint32_t first = FIELD(uint32_t, self, 0x134);
        uint32_t last = FIELD(uint32_t, self, 0x138);
        CALL(Vec_Erase, (uint8_t *)(self + 0x130), first, last);
    }
    CALL(OwnVec_Clear, (uint8_t *)(self + 0x130));
    CALL(sub_549630, (uint8_t *)(self + 0xd4));
    CALL(sub_45cfe0, (uint32_t *)(self + 0xac));

    p = FIELD(uint32_t, self, 0xa0);
    if (p != 0) {
        ref = *(uint8_t *)(p - 1);
        if (ref == 0 || ref == 0xff) {
            CALL(sub_54a2d0, p - 1);
        } else {
            *(uint8_t *)(p - 1) = (uint8_t)(ref - 1);
        }
    }
    FIELD(uint32_t, self, 0xa0) = 0;
    FIELD(uint32_t, self, 0xa4) = 0;
    FIELD(uint32_t, self, 0xa8) = 0;

    FIELD(uint32_t, self, 0x20) = 0x5da4b0u;
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), (uint8_t *)(self + 0x20), 0x7fffffffu);
    CALL(Vec_ClearOwned, (uint8_t *)(self + 0x7c));
    CALL(OwnVec_Clear, (uint8_t *)(self + 0x7c));
    CALL(sub_549630, (uint8_t *)(self + 0x20));
    return CALL(sub_45cfe0, (uint32_t *)self);
}
