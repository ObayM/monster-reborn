#include "../decomp.h"

/* destructor for a large game object: resets vtables, destroys sub-objects and frees its buffers */
GAME_FN(0x4597d0, THISCALL, void, sub_4597d0, (uint8_t *self)) {
    FIELD(uint32_t, self, 0x00) = 0x5db434;

    FIELD(uint32_t, self, 0x3b4) = 0x5db470;
    CALL(SharedRef_Release_40eaa0, self + 0x3b4);
    FIELD(uint32_t, self, 0x3b4) = 0x5da448;

    FIELD(uint32_t, self, 0x3a0) = 0x5db478;
    CALL(SharedVecRef_Release, self + 0x3a0);
    FIELD(uint32_t, self, 0x3a0) = 0x5da448;

    FIELD(uint32_t, self, 0x38c) = 0x5db480;
    CALL(SharedRef_Release, self + 0x38c);
    FIELD(uint32_t, self, 0x38c) = 0x5da448;
    CALL(RefString_Release, self + 0x364, 1);

    CALL(sub_54a2d0, FIELD(uint32_t, self, 0x358));
    FIELD(uint32_t, self, 0x358) = 0;
    FIELD(uint32_t, self, 0x35c) = 0;
    FIELD(uint32_t, self, 0x360) = 0;

    CALL(sub_54a2d0, FIELD(uint32_t, self, 0x200));
    FIELD(uint32_t, self, 0x200) = 0;
    FIELD(uint32_t, self, 0x204) = 0;
    FIELD(uint32_t, self, 0x208) = 0;

    CALL(VectorDtorIterator_5c3c2d, self + 0xfc, 0x10, 0x10, AT_Buffer_Free_45b9f0);

    CALL_THIS(AT_Range_CleanupEntries, self + 0xec, FIELD(uint32_t, self, 0xf0), FIELD(uint32_t, self, 0xf4));
    CALL(sub_54a2d0, FIELD(uint32_t, self, 0xf0));
    FIELD(uint32_t, self, 0xf0) = 0;
    FIELD(uint32_t, self, 0xf4) = 0;
    FIELD(uint32_t, self, 0xf8) = 0;

    CALL(TextState_Destroy, self + 0x7c);
    CALL(TextState_Destroy, self + 0xc);

    FIELD(uint32_t, self, 0x00) = 0x5da8dc;
}
