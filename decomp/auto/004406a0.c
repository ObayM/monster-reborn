#include "../decomp.h"

/* Destroys an object: releases its embedded arrays, vectors, shared reference and string, then calls the base destructor. */
GAME_FN(0x4406a0, THISCALL, uint32_t, Destructor_4406a0, (uint8_t *self)) {
    CALL(VectorDtorIterator_5c3c2d, self + 0xe8, 0xb8, 2, 0x4188f0);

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

    {
        uint32_t str = FIELD(uint32_t, self, 0x38);
        if (str != 0) {
            uint8_t *ref = (uint8_t *)(str - 1);
            uint8_t count = *ref;
            if (count == 0 || count == 0xff) {
                CALL(sub_54a2d0, ref);
            } else {
                *ref = (uint8_t)(count - 1);
            }
        }
    }

    FIELD(uint32_t, self, 0x38) = 0;
    FIELD(uint32_t, self, 0x3c) = 0;
    FIELD(uint32_t, self, 0x40) = 0;

    FIELD(uint32_t, self, 0x00) = 0x5dac44;
    return CALL(sub_45cfe0, self);
}
