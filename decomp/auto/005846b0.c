#include "../types/duel.h"

typedef struct {
    uint16_t card;  /* 0x00  the Elegant Egotist that was used */
    uint16_t from;  /* 0x02  low bit: the player */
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
            uint32_t player = step->from;
            CALL(Event_Post, ((player & 1) << 15) | 0x60, 0, 0, 0);
        }
        return 0;
    case 0x7e: {
        uint32_t picked;
        CALL(Table_GetEntry);
        picked = CALL(Selection_GetPickedType);
        if (picked == 1) {
            picked = CALL(Table_GetEntry);
            picked = CALL(Hand_FindCard, step->from & 1, picked);
            CALL(Summon_SpecialAsk, step->from & 1, CALL(Table_GetEntry), 1, 1, PLACE_HAND, picked);
        } else if (picked == 2) {
            picked = CALL(Table_GetEntry);
            CALL(Summon_SpecialAsk, step->from & 1, picked, 1, 1, PLACE_DECK, step->from & 1);
        }
        return 0x7d;
    }
    case 0x7f: {
        uint32_t kind = CALL(Card_Kind, step->card);
        CALL(Selection_Open, step->from & 1, 6, kind & 0xffff, 0);
        return 0x7e;
    }
    case 0x80:
        if (CALL(CanUse_ElegantEgotist, step, cause, 0) != 0) {
            if (CALL(Selection_Build, step->from & 1, KIND_ELEGANT_EGOTIST, 0) != 0) {
                uint32_t seats = GAME_VAR(uint32_t, ADDR(Duel_Seats));  /* bits 1 and 2: which players the computer plays */
                int32_t count, i;
                if (((((seats >> 1) & 3) >> (step->from & 1)) & 1) == 0) {
                    CALL(Dialog_SetText, 0x19);
                    return 0x7f;
                }
                count = (int32_t)CALL(Selection_Build, step->from & 1, KIND_ELEGANT_EGOTIST, 0);
                for (i = 0; i < count; i++) {
                    uint32_t kind = CALL(Card_Kind,
                        (uint32_t)(*(const uint16_t *)(ADDR(Selection_Cards) + i * 4) & 0xfff), 0) & 0xffff;
                    if (kind == KIND_HARPIE_LADY_SISTERS) {
                        CALL(Selection_Pick, (uint32_t)i);
                        return 0x7e;
                    }
                }
                for (i = 0; i < count; i++) {
                    uint32_t kind = CALL(Card_Kind,
                        (uint32_t)(*(const uint16_t *)(ADDR(Selection_Cards) + i * 4) & 0xfff), 0) & 0xffff;
                    if (kind == KIND_CYBER_HARPIE_LADY) {
                        CALL(Selection_Pick, (uint32_t)i);
                        return 0x7e;
                    }
                }
                for (i = 0; i < count; i++) {
                    uint32_t kind = CALL(Card_Kind,
                        (uint32_t)(*(const uint16_t *)(ADDR(Selection_Cards) + i * 4) & 0xfff), 0) & 0xffff;
                    if (kind == KIND_HARPIE_LADY) {
                        CALL(Selection_Pick, (uint32_t)i);
                        return 0x7e;
                    }
                }
                CALL(Cpu_PickCard, step->from & 1, step->card, 0);
                return 0x7e;
            } else {
                uint32_t seats = GAME_VAR(uint32_t, ADDR(Duel_Seats));
                if (((((seats >> 1) & 3) >> (step->from & 1)) & 1) == 0) {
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
