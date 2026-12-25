#include "../types/cursor.h"

/* the card in a player's place */
static Card *card_at(uint32_t player, uint32_t place)
{
    return (Card *)(ADDR(Place_Card) + place * sizeof(Place) + (player & 1) * sizeof(Player));
}

/* DUEL.list_step, read as the whole Duel_ListState */
static uint32_t list_step(void)
{
    return Duel_ListState >> 8 & 0x7f;
}

/* whether DUEL.list_step is past the five monster places */
static uint32_t all_places_asked(void)
{
    return (Duel_ListState & 0x7f00) > 0x400;
}

/* moves DUEL.list_step without touching the rest of the word, state is the word as last read */
static void add_list_step(uint32_t state, int32_t by)
{
    GAME_VAR(uint16_t, ADDR(Duel_ListState)) ^= (uint16_t)((((state & 0xff00) + by * 0x100) ^ state) & 0x7f00);
}

/* asks about every Milla the Temporal Magician in the monster places that can be used */
GAME_FN(0x5a7c50, CDECLCALL, uint32_t, Standby_AskMilla, (uint32_t player)) {
    if (IS_COMPUTER(player)) return 1;

    if (!all_places_asked()) {
        for (;;) {
            uint32_t place = list_step();
            Card *monster = card_at(player, place);
            uint32_t id = monster->id;
            if ((uint16_t)CALL(Card_Kind, id) == KIND_MILLA_THE_TEMPORAL_MAGICIAN
                && CALL(Place_CanUseFaceUp, player, place, id) != 0) {
                uint32_t name = CALL(Card_Name, FIELD(uint16_t, monster, 0) & 0xfff);
                char *text = (char *)(uintptr_t)(guest_frame() + 0x10);
                CALL(Format_ExpandString, text, 0xfa, name);
                CALL(Dialog_SetText, text);
                CALL(Dialog_SetKind, DIALOG_YES_NO, 0);
                add_list_step(Duel_ListState, 5);
                return 0;
            }
            add_list_step(Duel_ListState, 1);
            if (all_places_asked()) return 1;
        }
    }

    /* while the question is up the step is the place asked about plus 5 */
    uint32_t state = Duel_ListState;
    uint32_t place = (state >> 8 & 0x7f) - 5;
    if (Dialog_Answer != 0) {
        uint32_t card = card_at(player, place)->word;
        uint32_t serial = Card_Serial(card);
        uint32_t from = player << 15 | (place & 0x1f) | 0x20;
        CALL(Effect_QueueAlways, from << 16 | (card & 0xfff), serial);
        state = Duel_ListState;
    }
    add_list_step(state, -4);
    return all_places_asked();
}
