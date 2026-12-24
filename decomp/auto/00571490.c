#include "../cards.h"

/* sends a card from the table back to its owner's hand (or to pile 0xc for the cards 567ad0 knows) */
GAME_FN(0x571490, CDECLCALL, uint32_t, Command_571490, (void))
{
    uint32_t player = PLAYER, i = ARG(1);
    uint8_t *card = PLACE(player, i);
    if (STEP == 0) return ID(card) ? NEXT_STEP() : END_COMMAND();
    if (STEP > 1) { CALL_CDECL(0x5674b0, player, i); CALL_CDECL(0x56a700, player, i); return END_COMMAND(); }
    CALL_CDECL(0x5675c0, &MOVING, card);
    if ((uint16_t)CALL_CDECL(0x4022e0, MOVING & 0xfff) < 0x780 || (uint16_t)CALL_CDECL(0x4022e0, MOVING & 0xfff) > 0x783) {
        uint16_t from = (card[6] << 8 | (i & 0xff)) << 6 | player;
        uint32_t owner = MOVING >> 12 & 1, place = CALL_CDECL(0x567ad0, MOVING & 0xfff) ? 0xc : 0xd;
        show_move(MOVING, from, SPOT(owner, place, CALL_CDECL(0x567ad0, MOVING & 0xfff) != 0));
    }
    return NEXT_STEP();
}
