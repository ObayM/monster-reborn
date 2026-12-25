#include "../decomp.h"

/* state machine step: dispatches on a global mode byte and an object state word, calling one of two handlers */
GAME_FN(0x595530, CDECLCALL, uint32_t, sub_595530, (uint32_t param_1, uint32_t param_2)) {
    uint8_t mode = GAME_VAR(uint8_t, Ask_TargetStep);
    uint16_t state;

    if (mode != 0) {
        if (mode == 0x0a) {
            uint32_t bits = ((uint32_t)GAME_VAR(uint8_t, Duel_Seats) >> 1) & 3;
            uint32_t shift = *(uint8_t *)((uint8_t *)param_1 + 2) & 1;
            if (((bits >> shift) & 1) != 0) {
                GAME_VAR(uint16_t, Dialog_Answer) = 2;
            } else {
                CALL(Dialog_SetText, 0x109);
                CALL(Dialog_SetKind, 1, 0);
                mode = GAME_VAR(uint8_t, Ask_TargetStep);
            }
            uint8_t al = (uint8_t)(mode + 1);
            al ^= mode;
            GAME_VAR(uint16_t, Ask_TargetStep) ^= (uint16_t)al;
            return 0;
        }
        if (mode == 0x0b) {
            uint16_t w = GAME_VAR(uint16_t, Dialog_Answer);
            w = (uint16_t)(w + 1);
            *(uint16_t *)((uint8_t *)param_1 + 8) = w;
            GAME_VAR(uint16_t, Ask_TargetStep) &= 0xff00;
        }
    } else {
        uint32_t r = CALL(CanUse_Shift, param_1, param_2, 0);
        uint32_t r_is2 = (r == 2) ? 1 : 0;
        uint16_t w2 = *(uint16_t *)((uint8_t *)param_1 + 2);
        uint32_t flag = 0;
        if ((w2 & 0xfc0) == 0x480) {
            uint32_t bit = w2 & 1;
            if ((uint32_t)*(uint8_t *)((uint8_t *)param_1 + 0x10) != bit &&
                (uint32_t)*(uint8_t *)((uint8_t *)param_1 + 0x12) == bit) {
                if (CALL(Effect_CountTargets, param_1) != 0)
                    flag = 1;
            }
        }
        if (r_is2) {
            if (flag) {
                uint16_t cur = GAME_VAR(uint16_t, Ask_TargetStep);
                GAME_VAR(uint16_t, Ask_TargetStep) = (uint16_t)((cur & 0xff0a) | 0x0a);
                return 0;
            }
            *(uint16_t *)((uint8_t *)param_1 + 8) = 1;
        } else {
            *(uint16_t *)((uint8_t *)param_1 + 8) = 2;
        }
    }

    state = *(uint16_t *)((uint8_t *)param_1 + 8);
    if (state == 1)
        return CALL(sub_595360, param_1, param_2);
    if (state == 2)
        return CALL(Ask_596910, param_1, param_2);
    return 1;
}
