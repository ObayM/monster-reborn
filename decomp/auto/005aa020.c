#include "../types/cursor.h"

/* Painful Choice and Chosen One. The computer answers at random, a player is asked step by step */
GAME_FN(0x5aa020, CDECLCALL, uint32_t, Ask_PickFromList, (uint32_t player, uint32_t card)) {
    if (IS_COMPUTER(player)) {
        uint32_t kind = (uint16_t)CALL(Card_Kind, card);
        if (kind == KIND_PAINFUL_CHOICE) {
            int32_t pick = CALL(Rand_Range, 5);
            DUEL.question.results[0] = DUEL.question.args[1 + pick];
        } else if (kind == KIND_CHOSEN_ONE) {
            int32_t pick = CALL(Rand_Range, 3);
            DUEL.question.results[0] = DUEL.question.args[1 + pick];
        }
        return 1;
    }

    uint32_t step = DUEL.question.step;
    if (step == 0) {
        CALL(Dialog_SetText, STR(0xf6, "Select one card from the list."));
    } else if (step == 1) {
        uint32_t kind = (uint16_t)CALL(Card_Kind, card);
        if (kind == KIND_PAINFUL_CHOICE) {
            kind = (uint16_t)CALL(Card_Kind, card);
            CALL(Selection_Open, player, PICK_SET_SPELL | PICK_SPELL, kind, 1);
        } else if (kind == KIND_CHOSEN_ONE) {
            kind = (uint16_t)CALL(Card_Kind, card);
            CALL(Selection_Open, player, PICK_HAND | PICK_TRAP | PICK_MONSTER, kind, 0);
        }
    } else {
        uint32_t entry = CALL(Table_GetEntry, 0);
        DUEL.question.results[0] = *(uint16_t *)entry & 0xfff;
        return 1;
    }
    DUEL.question.step++;
    return 0;
}
