#include "../cards.h"

/* two cards on the table change places */
GAME_FN(0x5718c0, CDECLCALL, uint32_t, Command_SwapPlaces, (void))
{
    uint32_t player = ARG(1) & 0xff, place = ARG(1) >> 8;
    uint32_t player2 = ARG(2) & 0xff, place2 = ARG(2) >> 8;
    Place *a = PLACE_OF(player, place), *b = PLACE_OF(player2, place2);
    uint8_t keep[0x90];
    switch (STEP) {
    case 0:
        if (!a->card.id || !b->card.id) return END_COMMAND();
        CALL(MemCopy, keep, b, 0x90);
        CALL(MemCopy, b, a, 0x90);
        CALL(MemCopy, a, keep, 0x90);
        a->state &= ~(1u << PLACE_FLAG_POSITION_LOCKED);
        b->state &= ~(1u << PLACE_FLAG_POSITION_LOCKED);
        /* both places stay empty while the cards fly: their ids wait in the command */
        uint32_t at = place << 8 | player, at2 = place2 << 8 | player2, spare = place2 << 8 | ((player2 + 2) & 0xff);
        CALL(Field_RepointLinks, at, spare);
        CALL(Field_RepointLinks, at2, at);
        CALL(Field_RepointLinks, spare, at2);
        MOVING = (MOVING & ~0xfffu) | b->card.id;
        ARG(3) = a->card.id;
        a->card.word &= ~0xfffu;
        b->card.word &= ~0xfffu;
        return NEXT_STEP();
    case 1: {
        uint16_t from = (FIELD(uint8_t, a, 6) << 8 | place) << 6 | (player & 1);
        uint16_t to = (FIELD(uint8_t, b, 6) << 8 | place2) << 6 | (player2 & 1);
        CALL(CardAnim_Swap, &from, &to);
        return NEXT_STEP();
    }
    case 2:
        a->card.word = (a->card.word & ~0xfffu) | (ARG(3) & 0xfff);
        b->card.word = (b->card.word & ~0xfffu) | (MOVING & 0xfff);
    }
    return END_COMMAND();
}
