#include "../types/cursor.h"

/* Asks a player to discard a card, or the computer picks one */
GAME_FN(0x5a90e0, CDECLCALL, uint32_t, Ask_Discard, (uint32_t player, uint32_t count, uint32_t filter, uint32_t to_grave)) {
    if (PLAYER_OF(player)->hand_count == 0)
        return 1;

    uint32_t step = (DUEL.question.state >> 9) & 0x7f;
    if (step == 0) {
        Discard_Left = (Discard_Left & ~0xffu) | (count & 0xff);
    } else if (step == 1) {
        if (!IS_COMPUTER(player)) {
            CALL(Cursor_Set, player, PLACE_HAND, 0);
            CALL(Dialog_SetText, STR(0xeb, "Discard from your hand."));
            CALL(Dialog_SetKind, DIALOG_DISCARD, 0);
        } else if ((Discard_Left & 0xff) != 0) {
            int32_t pick = (int32_t)CALL(Cpu_PickDiscardOf, player, filter, 0, 0);
            CALL(Hand_Discard, player, pick, to_grave);
            uint32_t left = Discard_Left;
            Discard_Left = left ^ (((left - 1) ^ left) & 0xff);
            return 0;
        }
    } else {
        return 1;
    }

    uint16_t state = DUEL.question.state;
    DUEL.question.state = (uint16_t)(((state & 0xfe00) + 0x200) ^ (state & 0x1ff));
    return 0;
}
