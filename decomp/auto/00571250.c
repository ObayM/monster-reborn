#include "../cards.h"

/* sends a card from the table to its owner's pile (0xb, or 0xc for the cards 567ad0 knows) */
GAME_FN(0x571250, CDECLCALL, uint32_t, Command_571250, (void))
{
    uint32_t player = PLAYER, i = ARG(1);
    uint8_t *card = PLACE(player, i);
    if (STEP == 0) return ID(card) ? NEXT_STEP() : END_COMMAND();
    if (STEP > 1) { CALL_CDECL(0x56a680, player, i); return END_COMMAND(); }
    CALL_CDECL(0x5675c0, &MOVING, card);
    CALL_CDECL(0x5674b0, player, i);
    if ((uint16_t)CALL_CDECL(0x4022e0, MOVING & 0xfff) < 0x780 || (uint16_t)CALL_CDECL(0x4022e0, MOVING & 0xfff) > 0x783) {
        uint16_t from = (card[6] << 8 | (i & 0xff)) << 6 | player;
        uint32_t owner = MOVING >> 12 & 1, place = CALL_CDECL(0x567ad0, MOVING & 0xfff) ? 0xc : 0xb;
        uint32_t index = CALL_CDECL(0x567ad0, MOVING & 0xfff) ? 1 : COUNT(owner, 4);
        show_move(MOVING, from, PILE_SPOT(owner, place, index));
    }
    return NEXT_STEP();
}
