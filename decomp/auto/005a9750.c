#include "../types/duel.h"

/* reads the spot the pick ended with into the question's results, and finishes the question */
static uint32_t take_picked_card(void) {
    uint32_t value = *(uint32_t *)CALL(Table_GetEntry);
    Question_Result = (uint16_t)value;
    Question_Result2 = (uint16_t)(value >> 16);
    return 1;
}

/* The Shallow Grave, Spear Cretin and Gilasaurus */
GAME_FN(0x5a9750, CDECLCALL, uint32_t, Ask_SummonFromGrave, (uint32_t player, uint32_t card, uint32_t extra)) {
    switch (DUEL.question.step) {
    case 0:
        if (IS_COMPUTER(player)) {
            CALL(Cpu_PickCard, player, card, extra);
            return take_picked_card();
        }
        {
            uint32_t kind = CALL(Card_Kind, card) & 0xffff;
            if (kind == KIND_SPEAR_CRETIN || kind == KIND_GILASAURUS) {
                CALL(Dialog_SetText, 0xf0);
            } else if (kind == KIND_THE_SHALLOW_GRAVE) {
                CALL(Dialog_SetText, 0xef);
            } else {
                return 1;
            }
        }
        break;

    case 1:
        CALL(Selection_Open, player, 6, CALL(Card_Kind, card) & 0xffff, extra & 0xffff);
        break;

    default:
        return take_picked_card();
    }
    DUEL.question.step++;
    return 0;
}
