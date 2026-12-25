#include "../decomp.h"

GAME_FN(0x57d6a0, CDECLCALL, uint32_t, Cost_UltimateOffering, (uint32_t param1, uint32_t param2)) {
    uint32_t phase = ((uint32_t)Ask_CostStep >> 8) & 0xff;

    if (phase == 0) {
        if ((*(uint8_t *)(param1 + 3) & 0x30) != 0) {
            Dialog_Answer = 1;
        } else {
            uint32_t r = CALL(CanUse_UltimateOffering, param1, param2, 0);
            if (r == 2) {
                uint32_t a = Duel_Seats;
                uint32_t b = *(uint8_t *)(param1 + 2) & 1;
                if ((((a >> 1) & 3) >> (b & 31)) & 1) {
                    Dialog_Answer = 0;
                } else {
                    CALL(Dialog_SetText, 0x10e);
                    CALL(Dialog_SetKind, 1, 0);
                }
                uint32_t oldv = Ask_CostStep;
                Ask_CostStep = (uint16_t)(((oldv & 0xff00) + 0x100) ^ (oldv & 0xff));
                return 0;
            }
            Dialog_Answer = 0;
        }
        uint32_t oldv = Ask_CostStep;
        Ask_CostStep = (uint16_t)(((oldv & 0xff00) + 0x100) ^ (oldv & 0xff));
        return 0;
    }

    if (phase == 1) {
        uint16_t v = Dialog_Answer;
        *(uint16_t *)(param1 + 6) = v;
        if (v != 0) {
            CALL(Cost_PayLife, param1, param2);
        }
        return 1;
    }

    return 1;
}
