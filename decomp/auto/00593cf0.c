#include "../decomp.h"

/* step handler for a game object: clears mask bits and probes/updates state depending on globals */
typedef struct TargetObj TargetObj;
struct TargetObj {
    uint8_t field00;   /* 0x00 */
    uint8_t field01;   /* 0x01 */
    uint8_t flags;     /* 0x02 */
    uint8_t field03;   /* 0x03 */
    uint16_t mask;     /* 0x04 */
};
_Static_assert(offsetof(TargetObj, flags) == 0x02 && offsetof(TargetObj, mask) == 0x04, "TargetObj");

GAME_FN(0x593cf0, CDECLCALL, uint32_t, Ask_BlastJuggler, (TargetObj *self)) {
    uint8_t b = GAME_VAR(uint8_t, Duel_Seats);
    uint32_t sel = ((uint32_t)b >> 1) & 3;

    if ((sel >> (self->flags & 1)) & 1) {
        uint32_t count = 0;
        int32_t outer, inner;

        self->mask = (uint16_t)(self->mask & 0x1fff);
        if ((int32_t)CALL(Effect_CountTargets, self) < 2)
            return 1;

        for (outer = 0; outer < 2; outer++) {
            uint32_t bv = (uint32_t)(self->flags & 1) ^ (uint32_t)(outer == 0);

            for (inner = 0; inner < 5; inner++) {
                uint32_t arg = ((uint32_t)inner << 8) | bv;
                if (CALL(Target_BlastJuggler, self, arg) != 0) {
                    CALL(Effect_AddTarget, self, bv, (uint32_t)inner);
                    count++;
                    if (count == 2)
                        return 1;
                }
            }
        }
        return 1;
    }

    switch (GAME_VAR(uint8_t, Ask_TargetStep)) {
    case 0:
        self->mask = (uint16_t)(self->mask & 0x1fff);
        if ((int32_t)CALL(Effect_CountTargets, self) < 2)
            return 1;
        GAME_VAR(uint8_t, Ask_TargetStep) = (uint8_t)(GAME_VAR(uint8_t, Ask_TargetStep) + 1);
        return 0;
    case 1:
        CALL(Dialog_SetText, 0x69);
        GAME_VAR(uint8_t, Ask_TargetStep) = (uint8_t)(GAME_VAR(uint8_t, Ask_TargetStep) + 1);
        return 0;
    case 2: {
        uint32_t v44, sum, arg, s;
        if ((GAME_VAR(uint32_t, Input_Pressed) & 0x102) != 0) {
            GAME_VAR(uint8_t, Ask_TargetStep) = (uint8_t)(GAME_VAR(uint8_t, Ask_TargetStep) - 1);
            return 0;
        }
        CALL(Hint_WrongTarget);
        if (CALL(Pick_ClickedOn, 0xe000e0) == 0)
            return 0;
        v44 = GAME_VAR(uint32_t, Cursor_Player);
        sum = GAME_VAR(uint32_t, Cursor_Index) + GAME_VAR(uint32_t, Cursor_Place);
        arg = ((sum & 0xff) << 8) | (v44 & 0xff);
        if (CALL(Target_BlastJuggler, self, arg) == 0)
            return 0;
        if (CALL(Ask_ConfirmTarget, self, v44, sum) == 0)
            return 0;
        s = CALL(Field_CountMonsters, 1);
        s += CALL(Field_CountMonsters, 0);
        if (s != 1) {
            GAME_VAR(uint8_t, Ask_TargetStep) = (uint8_t)(GAME_VAR(uint8_t, Ask_TargetStep) + 1);
            return 0;
        }
        return 1;
    }
    case 3:
        CALL(Dialog_SetText, 0x6a);
        GAME_VAR(uint8_t, Ask_TargetStep) = (uint8_t)(GAME_VAR(uint8_t, Ask_TargetStep) + 1);
        return 0;
    case 4: {
        uint32_t v44, sum, arg;
        if ((GAME_VAR(uint32_t, Input_Pressed) & 0x102) != 0) {
            GAME_VAR(uint8_t, Ask_TargetStep) = (uint8_t)(GAME_VAR(uint8_t, Ask_TargetStep) - 1);
            return 0;
        }
        CALL(Hint_WrongTarget);
        if (CALL(Pick_ClickedOn, 0xe000e0) == 0)
            return 0;
        v44 = GAME_VAR(uint32_t, Cursor_Player);
        sum = GAME_VAR(uint32_t, Cursor_Index) + GAME_VAR(uint32_t, Cursor_Place);
        arg = ((sum & 0xff) << 8) | (v44 & 0xff);
        if (CALL(Effect_GetTarget, self, 0) == arg)
            return 0;
        if (CALL(Target_BlastJuggler, self, arg) == 0)
            return 0;
        if (CALL(Ask_ConfirmTarget, self, v44, sum) == 0)
            return 0;
        return 1;
    }
    default:
        return 0;
    }
}
