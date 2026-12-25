#include "../types/duel.h"

/* End phase part of Graverobber: every card it took is shown and leaves the table */
GAME_FN(0x5a4c60, CDECLCALL, uint32_t, EndPhase_Graverobber, (uint32_t first_player)) {
    uint32_t list_state = Duel_ListState;
    if ((list_state & 0x7f00) >= 0x200)
        return 1;
    for (;;) {
        /* the list runs once per player: one step each, the step says which one */
        uint32_t player = ((list_state >> 8) & 0x7f) ^ first_player;
        if (CALL(Player_HasMark, player, KIND_GRAVEROBBER) == 0) {
            uint32_t state = Duel_ListState;
            uint32_t advance = (((state & 0xff00u) + 0x100u) ^ state) & 0x7f00u;
            Duel_ListState = (state & 0xffff0000u) | ((state ^ advance) & 0xffffu);
            list_state = Duel_ListState;
            if ((list_state & 0x7f00) >= 0x200)
                return 1;
            continue;
        }

        uint32_t base = (player & 1) * 0xd44u;

        /* every card of the hand that Graverobber took is shown and discarded */
        int32_t index = (int32_t)*(uint8_t *)(ADDR(Player_HandCount) + base) - 1;
        if (index >= 0) {
            uint8_t *card = (uint8_t *)(ADDR(Player_Hand) + base) + (uint32_t)index * 4;
            do {
                uint32_t word = *(uint32_t *)card;
                uint32_t serial = ((word >> 12) & 1) + ((word >> 24) & 0x7f) * 2;
                if (CALL(Player_FindStolenCard, player, serial) != 0) {
                    uint32_t card_id = CALL(Card_FromKind, KIND_GRAVEROBBER);
                    CALL(Event_ShowCard, player, card_id);
                    CALL(Hand_Discard, player, (uint32_t)index, 0);
                }
                index--;
                card -= 4;
            } while (index >= 0);
        }

        /* every face down spell or trap it took is shown and goes to the graveyard */
        {
            uint8_t *card = (uint8_t *)(ADDR(SpellPlace_Card) + base);
            int32_t place = 5;
            do {
                uint32_t word = *(uint32_t *)card;
                if ((word & 0xfff) != 0 && (card[6] & 2) == 0) {
                    uint32_t serial = ((word >> 12) & 1) + ((word >> 24) & 0x7f) * 2;
                    if (CALL(Player_FindStolenCard, player, serial) != 0) {
                        uint32_t card_id = CALL(Card_FromKind, KIND_GRAVEROBBER);
                        CALL(Event_ShowCard, player, card_id);
                        uint32_t grave_id = CALL(Card_FromKind, KIND_GRAVEROBBER) & 0xffff;
                        CALL(Place_SendToGrave, player, (uint32_t)place, 0, grave_id);
                    }
                }
                place++;
                card += 0x90;
            } while (place <= 10);
        }

        {
            uint32_t state = Duel_ListState;
            uint32_t advance = (((state & 0xff00u) + 0x100u) ^ state) & 0x7f00u;
            Duel_ListState = (state & 0xffff0000u) | ((state ^ advance) & 0xffffu);
        }
        return 0;
    }
}
