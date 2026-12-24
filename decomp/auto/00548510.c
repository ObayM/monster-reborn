#include "../decomp.h"

/* destructor-like cleanup: resets vtables, releases two cached objects, and restores base vtable */
GAME_FN(0x548510, THISCALL, uint32_t, sub_548510, (uint32_t *self)) {
    uint32_t arg;
    uint32_t count;
    uint8_t oldFlag;
    uint32_t *obj;

    self[0] = 0x5dc968;
    *(uint32_t *)((uint8_t *)self + 0x208) = 0x5dc964;

    CALL_THIS(0x548660, self);

    arg = (-(uint32_t)(self != NULL)) & ((uint32_t)self + 0x208);
    CALL_CDECL(0x494000, arg);

    count = GAME_VAR(uint32_t, 0xa3ee28) - 1;
    GAME_VAR(uint32_t, 0xa3ee28) = count;
    if (count == 0) {
        oldFlag = GAME_VAR(uint8_t, 0xa3ee20);
        GAME_VAR(uint8_t, 0xa3ee20) = 0;
        if (oldFlag == 0) {
            GAME_VAR(uint32_t *, 0xa3ee24) = NULL;
        } else {
            obj = GAME_VAR(uint32_t *, 0xa3ee24);
            GAME_VAR(uint32_t *, 0xa3ee24) = NULL;
            if (obj != NULL) {
                CALL_THIS(((uint32_t *)*obj)[0], obj, 1);
            }
        }
    }

    count = GAME_VAR(uint32_t, 0x5f6d50) - 1;
    GAME_VAR(uint32_t, 0x5f6d50) = count;
    if (count == 0) {
        oldFlag = GAME_VAR(uint8_t, 0x5f6d48);
        GAME_VAR(uint8_t, 0x5f6d48) = 0;
        if (oldFlag == 0) {
            GAME_VAR(uint32_t *, 0x5f6d4c) = NULL;
        } else {
            obj = GAME_VAR(uint32_t *, 0x5f6d4c);
            GAME_VAR(uint32_t *, 0x5f6d4c) = NULL;
            if (obj != NULL) {
                CALL_THIS(((uint32_t *)*obj)[0], obj, 1);
            }
        }
    }

    return CALL_THIS(0x5477c0, self);
}
