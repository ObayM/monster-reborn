#include "../cards.h"

GAME_FN(0x573010, CDECLCALL, uint32_t, Command_GraveIntoDeck, (void))
{
    uint32_t player = PLAYER;
    if (STEP) return STATE & 0xff;
    uint16_t *count = &COUNT(player, 6);
    if (!(*count & 0xff)) return END_COMMAND();
    CALL(Card_Copy, &MOVING, CALL(Card_At, player, 0xe, (*count & 0xff) - 1));
    uint16_t from = SPOT(player, 0xe, *count - 1) | 0x8000;
    uint32_t place = CALL(Card_IsFusion, MOVING & 0xfff) ? 0xc : 0xd;
    CALL(Card_TakeAway, player, 0xe, (*count & 0xff) - 1);
    CALL(Card_PutAt, player, place, 0, &MOVING);
    return show_move(MOVING, from, SPOT(player, place, 0));
}
