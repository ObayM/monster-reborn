#include "../decomp.h"

/* One state-machine step for the entity described by param_1; returns the next state code */
typedef struct {
    uint16_t w0; /* 0x00 */
    uint16_t w1; /* 0x02 */
    uint8_t  b4; /* 0x04 */
} StepArg_5846b0;
_Static_assert(offsetof(StepArg_5846b0, w0) == 0 && offsetof(StepArg_5846b0, w1) == 2 && offsetof(StepArg_5846b0, b4) == 4, "StepArg_5846b0");

GAME_FN(0x5846b0, CDECLCALL, uint16_t, Run_ElegantEgotist, (StepArg_5846b0 *param_1, uint32_t param_2)) {
    if ((param_1->b4 & 4) != 0)
        return 0;

    switch (Ask_RunStep) {
    case 0x7d:
        if (CALL(Selection_GetPickedType) == 2) {
            uint32_t w = param_1->w1;
            CALL(Event_Post, ((w & 1u) << 15) | 0x60u, 0, 0, 0);
        }
        return 0;
    case 0x7e: {
        uint32_t r;
        CALL(Table_GetEntry);
        r = CALL(Selection_GetPickedType);
        if (r == 1) {
            r = CALL(Table_GetEntry);
            r = CALL(Hand_FindCard, (uint32_t)(param_1->w1 & 1u), r);
            CALL(Summon_SpecialAsk, (uint32_t)(param_1->w1 & 1u), CALL(Table_GetEntry), 1, 1, 0xb, r);
        } else if (r == 2) {
            r = CALL(Table_GetEntry);
            CALL(Summon_SpecialAsk, (uint32_t)(param_1->w1 & 1u), r, 1, 1, 0xd, (uint32_t)(param_1->w1 & 1u));
        }
        return 0x7d;
    }
    case 0x7f: {
        uint32_t v = CALL(Card_Kind, (uint32_t)param_1->w0);
        CALL(Selection_Open, (uint32_t)(param_1->w1 & 1u), 6, v & 0xffffu, 0);
        return 0x7e;
    }
    case 0x80:
        if (CALL(CanUse_ElegantEgotist, (uint32_t)param_1, param_2, 0) != 0) {
            if (CALL(Selection_Build, (uint32_t)(param_1->w1 & 1u), 0x13d, 0) != 0) {
                uint32_t g = GAME_VAR(uint32_t, ADDR(Duel_Seats));
                int32_t n, i;
                if (((((g >> 1) & 3) >> (param_1->w1 & 1u)) & 1) == 0) {
                    CALL(Dialog_SetText, 0x19);
                    return 0x7f;
                }
                n = (int32_t)CALL(Selection_Build, (uint32_t)(param_1->w1 & 1u), 0x13d, 0);
                for (i = 0; i < n; i++) {
                    uint32_t rv = CALL(Card_Kind, (uint32_t)(*(const uint16_t *)(ADDR(Selection_Cards) + (uint32_t)i * 4u) & 0xfffu), 0) & 0xffffu;
                    if (rv == 0x3e) {
                        CALL(Selection_Pick, (uint32_t)i);
                        return 0x7e;
                    }
                }
                for (i = 0; i < n; i++) {
                    uint32_t rv = CALL(Card_Kind, (uint32_t)(*(const uint16_t *)(ADDR(Selection_Cards) + (uint32_t)i * 4u) & 0xfffu), 0) & 0xffffu;
                    if (rv == 0x4e1) {
                        CALL(Selection_Pick, (uint32_t)i);
                        return 0x7e;
                    }
                }
                for (i = 0; i < n; i++) {
                    uint32_t rv = CALL(Card_Kind, (uint32_t)(*(const uint16_t *)(ADDR(Selection_Cards) + (uint32_t)i * 4u) & 0xfffu), 0) & 0xffffu;
                    if (rv == 0x3d) {
                        CALL(Selection_Pick, (uint32_t)i);
                        return 0x7e;
                    }
                }
                CALL(Cpu_PickCard, (uint32_t)(param_1->w1 & 1u), (uint32_t)param_1->w0, 0);
                return 0x7e;
            } else {
                uint32_t g = GAME_VAR(uint32_t, ADDR(Duel_Seats));
                if (((((g >> 1) & 3) >> (param_1->w1 & 1u)) & 1) == 0) {
                    CALL(Dialog_SetText, 0x15);
                    return 1;
                }
            }
        }
        return 0;
    default:
        return 0;
    }
}
