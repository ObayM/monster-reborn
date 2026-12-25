#include "../cards.h"

/* Mesmeric Control: mark its card, remembering whether the turn player is the one the card belongs to */
GAME_FN(0x588380, CDECLCALL, uint32_t, Run_MesmericControl, (Effect *effect)) {
    uint32_t player = effect->targets[0] & 1;

    if (effect->negated)
        return (uint32_t)(uintptr_t)effect & 0xffff0000u;

    uint32_t from = ((uint32_t)(uintptr_t)effect & 0xffff0000u) | effect->id;
    uint32_t mark = LINK_MARK | (TURN_OF != player) << 4;
    return CALL(Player_AddMark, player, from, mark) & 0xffff0000u;
}
