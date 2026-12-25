#include "../cards.h"

/* sends a card from the table to the grave, or with ARG(2) out of the game */
GAME_FN(0x573e30, CDECLCALL, uint32_t, Command_573e30, (void))
{
    uint32_t player = PLAYER, i = ARG(1), away = ARG(2);
    if (STEP) return END_COMMAND();
    uint32_t *p = (uint32_t *)CALL(Card_At, player, i, 0);
    *p = (*p & ~0x80000u) | 0x100000;
    uint8_t *card = PLACE(player, i);
    if (player == (CARD(card) >> 12 & 1) && (int)i < 5 && ((uint16_t)CALL(Card_Kind, CARD(card) & 0xfff) < 0x780 || (uint16_t)CALL(Card_Kind, CARD(card) & 0xfff) > 0x783) && !away)
        GAME_VAR(uint32_t, Player_State + player * SIDE) |= 0x1000000;
    CALL(CopyWord_5675c0, &MOVING, card);
    CALL(Place_MoveToGraveOrBanished, player, i, away);
    show_move(MOVING, (card[6] << 8 | (i & 0xff)) << 6 | player, ((away ? 0xf : 0xe) | 0xc020) << 1 | (MOVING >> 12 & 1));
    return NEXT_STEP();
}
