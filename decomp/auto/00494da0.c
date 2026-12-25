#include "../decomp.h"

/* the extra 0 args stand in for the saved ebx the original pushes before its later calls */
/* clamps value to [0, max] and stores it at +0x38 when vtable+0x44 is nonzero, else updates sub-object at +0x8 */
GAME_FN(0x494da0, THISCALL, uint32_t, MusicPlayer_SetPosition, (void *self, int32_t value)) {
    int32_t max = (int32_t)CALL_THIS((*(uint32_t **)self)[0x30 / 4], self);
    if (value > max) {
        value = (int32_t)CALL_THIS((*(uint32_t **)self)[0x30 / 4], self);
    }
    if (value < 0) {
        value = 0;
    }
    if ((uint8_t)CALL_THIS((*(uint32_t **)self)[0x44 / 4], self) != 0) {
        FIELD(int32_t, self, 0x38) = value;
        return 0;
    }
    uint8_t flag = (uint8_t)CALL_THIS((*(uint32_t **)self)[0x1c / 4], self, 0);
    CALL_THIS((*(uint32_t **)self)[0x14 / 4], self, 0);
    void *sub = FIELD(void *, self, 0x8);
    CALL_THIS((*(uint32_t **)sub)[0x3c / 4], sub, value, 0);
    if (flag != 0) {
        return CALL_THIS((*(uint32_t **)self)[0xc / 4], self);
    }
    return 0;
}
