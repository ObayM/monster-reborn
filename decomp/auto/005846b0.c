#include "../types/duel.h"

typedef struct {
    uint16_t card;  /* 0x00 */
    uint16_t from;  /* 0x02 */
    uint8_t  flags; /* 0x04 */
} ElegantEgotistStep;
_Static_assert(offsetof(ElegantEgotistStep, card) == 0 &&
               offsetof(ElegantEgotistStep, from) == 2 &&
               offsetof(ElegantEgotistStep, flags) == 4, "ElegantEgotistStep");

/* Elegant Egotist: special summon a Harpie from the hand or the deck */
GAME_FN(0x5846b0, CDECLCALL, uint16_t, Run_ElegantEgotist, (ElegantEgotistStep *step, uint32_t cause)) {
    if ((step->flags & 4) != 0)
        return 0;

    switch (Ask_RunStep) {
    case 0x7d:
        if (CALL(Selection_GetPickedType) == 2) {
            uint32_t from = step->from;
            CALL(Event_Post, ((from & 1u) << 15) | 0x60u, 0, 0, 0);
        }
        return 0;
    case 0x7e: {
        uint32_t value;
        CALL(Table_GetEntry);
        value = CALL(Selection_GetPickedType);
        if (value == 1) {
            value = CALL(Table_GetEntry);
            value = CALL(Hand_FindCard, (uint32_t)(step->from & 1u), value);
            CALL(Summon_SpecialAsk, (uint32_t)(step->from & 1u), CALL(Table_GetEntry), 1, 1,
                PLACE_HAND, value);
        } else if (value == 2) {
            value = CALL(Table_GetEntry);
            CALL(Summon_SpecialAsk, (uint32_t)(step->from & 1u), value, 1, 1, PLACE_DECK,
                (uint32_t)(step->from & 1u));
        }
        return 0x7d;
    }
    case 0x7f: {
        uint32_t kind = CALL(Card_Kind, (uint32_t)step->card);
        CALL(Selection_Open, (uint32_t)(step->from & 1u), 6, kind & 0xffffu, 0);
        return 0x7e;
    }
    case 0x80:
        if (CALL(CanUse_ElegantEgotist, (uint32_t)step, cause, 0) != 0) {
            if (CALL(Selection_Build, (uint32_t)(step->from & 1u), KIND_ELEGANT_EGOTIST, 0) != 0) {
                uint32_t seats = GAME_VAR(uint32_t, ADDR(Duel_Seats));
                int32_t count, i;
                if (((((seats >> 1) & 3) >> (step->from & 1u)) & 1) == 0) {
                    CALL(Dialog_SetText, 0x19);
                    return 0x7f;
                }
                count = (int32_t)CALL(Selection_Build, (uint32_t)(step->from & 1u), KIND_ELEGANT_EGOTIST, 0);
                for (i = 0; i < count; i++) {
                    uint32_t kind = CALL(Card_Kind,
                        (uint32_t)(*(const uint16_t *)(ADDR(Selection_Cards) + (uint32_t)i * 4u) & 0xfffu), 0)
                        & 0xffffu;
                    if (kind == KIND_HARPIE_LADY_SISTERS) {
                        CALL(Selection_Pick, (uint32_t)i);
                        return 0x7e;
                    }
                }
                for (i = 0; i < count; i++) {
                    uint32_t kind = CALL(Card_Kind,
                        (uint32_t)(*(const uint16_t *)(ADDR(Selection_Cards) + (uint32_t)i * 4u) & 0xfffu), 0)
                        & 0xffffu;
                    if (kind == KIND_CYBER_HARPIE_LADY) {
                        CALL(Selection_Pick, (uint32_t)i);
                        return 0x7e;
                    }
                }
                for (i = 0; i < count; i++) {
                    uint32_t kind = CALL(Card_Kind,
                        (uint32_t)(*(const uint16_t *)(ADDR(Selection_Cards) + (uint32_t)i * 4u) & 0xfffu), 0)
                        & 0xffffu;
                    if (kind == KIND_HARPIE_LADY) {
                        CALL(Selection_Pick, (uint32_t)i);
                        return 0x7e;
                    }
                }
                CALL(Cpu_PickCard, (uint32_t)(step->from & 1u), (uint32_t)step->card, 0);
                return 0x7e;
            } else {
                uint32_t seats = GAME_VAR(uint32_t, ADDR(Duel_Seats));
                if (((((seats >> 1) & 3) >> (step->from & 1u)) & 1) == 0) {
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
