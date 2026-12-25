#include "../types/chain.h"

/* Berfomet: asks whether to add Gazelle the King of Mythical Beasts from the deck to the hand */
GAME_FN(0x58e3a0, CDECLCALL, uint32_t, Run_Berfomet, (Effect *effect)) {
    uint8_t step = CHAIN_STATE.run_step;

    if (step == 0x7f) {
        if (Dialog_Answer == 0) {
            return 0;
        }
        if (CALL(CardBank_FindAndPost, effect->player, KIND_GAZELLE_THE_KING_OF_MYTHICAL_BEASTS) == 0) {
            return 0;
        }
        uint16_t from = effect->from;
        CALL(Event_Post, ((uint32_t)from << 15) | 0x1f, KIND_GAZELLE_THE_KING_OF_MYTHICAL_BEASTS, PLAYER_OF(from)->hand_count, 0);
        from = effect->from;
        uint32_t posted = CALL(Event_Post, ((from & 1) << 15) | 0x60, 0, 0, 0);
        return posted & 0xffff0000u;
    }

    if (step == 0x80) {
        uint32_t picked = CALL(Selection_Build, effect->player, KIND_BERFOMET, 0);
        if (picked == 0) {
            return 0;
        }
        if (IS_COMPUTER(effect->player)) {
            Dialog_Answer = 1;
            return (picked & 0xffff0000u) | 0x7f;
        }
        char text[0x100];
        uint32_t id = CALL(Card_FromKind, KIND_GAZELLE_THE_KING_OF_MYTHICAL_BEASTS);
        CALL(Format_ExpandString, text, 0x41, CALL(Card_Name, id));
        CALL(Dialog_SetText, text);
        uint32_t asked = CALL(Dialog_SetKind, 1, 0);
        return (asked & 0xffff0000u) | 0x7f;
    }

    return ((uint32_t)step - 0x80u) & 0xffff0000u;
}
