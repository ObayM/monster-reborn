#include "../types/cursor.h"

/* The discard question when the discard is a cost */
GAME_FN(0x5a91f0, CDECLCALL, uint32_t, Ask_DiscardCost, (uint32_t player, uint32_t count, uint32_t filter, uint32_t exclude, uint32_t require)) {
    uint32_t state = GAME_VAR(uint32_t, ADDR(Question_State));
    uint32_t step = (state & 0xffff) >> 9;

    if (step == 0) {
        uint32_t left = Discard_Left;
        Discard_Left = left ^ ((left ^ count) & 0xff);
    } else if (step == 1) {
        if (!IS_COMPUTER(player)) {
            CALL(Cursor_Set, player, PLACE_HAND, 0);
            CALL(Dialog_SetText, STR(0xeb, "Discard from your hand."));
            CALL(Dialog_SetKind, DIALOG_DISCARD, 0);
            state = GAME_VAR(uint32_t, ADDR(Question_State));
        } else if ((Discard_Left & 0xff) != 0) {
            int32_t pick = (int32_t)CALL(Cpu_PickDiscardOf, player, filter, exclude, require);
            CALL(Hand_Use, player, pick);
            uint32_t left = Discard_Left;
            Discard_Left = left ^ (((left - 1) ^ left) & 0xff);
            return 0;
        }
    } else {
        return 1;
    }

    Question_State = (uint16_t)(((state & 0xfe00) + 0x200) ^ (state & 0x1ff));
    return 0;
}
