#include "../cards.h"

/* a card on the table moves to another place, possibly of the other player */
GAME_FN(0x571670, CDECLCALL, uint32_t, Command_MoveToPlace, (void))
{
    uint32_t player = ARG(1) & 0xff, from_place = ARG(1) >> 8;
    uint32_t to_player = ARG(2) & 0xff, to_place = ARG(2) >> 8, step = STEP;
    uint8_t *old_place = PLACE(player, from_place), *new_place = PLACE(to_player, to_place);
    if (step == 0) {
        if (from_place > PLACE_FIELD || to_place > PLACE_FIELD) END_COMMAND();
        else NEXT_STEP();
        return player;
    }
    if (step == 1) {
        CALL(Card_Copy, &MOVING, CALL(Card_At, player, from_place, 0));
        uint16_t from = FIELD(uint16_t, old_place, 6) << 14 | (from_place & 0x1f) << 1 | (player & 1);
        uint16_t there = (from & 0xc000) | (to_place & 0x1f) << 1 | (to_player & 1);
        if (to_place >= PLACE_SPELL) there &= 0xbfff;
        show_move(MOVING, from, there);
        return NEXT_STEP();
    }
    CALL(MemCopy, new_place, old_place, 0x90);
    CALL(Card_Copy, new_place, &MOVING);
    CALL(MemZero, old_place, 0x90);
    Place_Leaving &= ~(1u << (player * 16 + from_place & 31));
    FIELD(uint32_t, new_place, 0x8c) &= ~0x20000u;
    if (to_place >= PLACE_SPELL) FIELD(uint16_t, new_place, 6) &= ~1;
    CALL(Field_RepointLinks, from_place << 8 | player, to_place << 8 | to_player);
    return END_COMMAND();
}
