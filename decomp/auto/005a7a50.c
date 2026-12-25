#include "../types/cursor.h"
#include "../types/events.h"

/* Asks about every set Curse of Fiend in the spell and trap row, one dialog per card */
GAME_FN(0x5a7a50, CDECLCALL, uint32_t, Standby_AskCurseOfFiend, (uint32_t player)) {
    uint8_t buf[256] = {0};

    uint32_t state = Duel_ListState;
    uint32_t place_no = (state >> 8) & 0x7f;
    if (place_no != 0) {
        /* the question was asked before, place_no is the place of the card it was asked about */
        if (Dialog_Answer == 0)
            return 1;
        uint32_t side = player & 1;
        /* PLAYERS[side].places[place_no].card, counted in dwords */
        uint32_t card_offset = place_no * 0x24 + side * 0x351;
        uint32_t id = ((uint32_t *)ADDR(Place_Card))[card_offset] & 0xfff;
        CALL(Event_Post, (player != 0 ? 0x8000u : 0u) | EVENT_USE_SET_CARD, place_no, 0, 0);
        uint32_t card = ((uint32_t *)ADDR(Place_Card))[card_offset];
        CALL(Effect_QueueAlways, (((place_no & 0x1f) | (player << 15)) << 16) | id,
             ((card >> 12) & 1) + (((card >> 24) & 0x7f) << 1));
        state = Duel_ListState;
        Duel_ListState = (state & 0xffff0000u) | (state & 0x80ffu);  /* the step is done, on to the next entry */
        return 0;
    }

    state = Duel_ListState;
    Duel_ListState = (state & 0xffff0000u) | (((state & 0x85ffu) | 0x500u) & 0xffffu);  /* start at place 5 */
    for (;;) {
        state = Duel_ListState;
        if ((state & 0x7f00u) >= 0xa00u)
            return 1;
        place_no = (state >> 8) & 0x7f;
        uint32_t side = player & 1;
        uint32_t card_offset = place_no * 0x24 + side * 0x351;
        uint32_t id = ((uint32_t *)ADDR(Place_Card))[card_offset] & 0xfff;
        uint32_t result = CALL(Card_Kind, id);
        if ((uint16_t)result == KIND_CURSE_OF_FIEND) {
            result = CALL(Place_CanUseSet, player, place_no, id);
            if (result != 0) {
                uint32_t computer_sides = (uint32_t)(Duel_Seats >> 1) & 3u;
                if ((computer_sides >> (player & 31)) & 1u) {
                    Dialog_Answer = 1;
                    return 0;
                }
                uint16_t card = *(uint16_t *)((uint32_t *)ADDR(Place_Card) + card_offset);
                id = card & 0xfff;
                result = CALL(Card_Name, id);
                CALL(Format_ExpandString, buf, STR(0xfa, "Activate the effect of @2%s@0?"), result);
                CALL(Dialog_SetText, buf);
                CALL(Dialog_SetKind, DIALOG_YES_NO, 0);
                return 0;
            }
        }
        /* on to the next place, the step field wraps back to 0 past the end of the row */
        state = Duel_ListState;
        uint32_t advanced = (((state & 0xff00u) + 0x100u) ^ state) & 0x7f00u;
        Duel_ListState = (state & 0xffff0000u) | ((state ^ advanced) & 0xffffu);
    }
}
