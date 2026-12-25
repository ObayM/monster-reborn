#include "../cards.h"

/* Mesmeric Control: mark its card, remembering whether the turn player is the one the card belongs to */
GAME_FN(0x588380, CDECLCALL, uint32_t, Run_MesmericControl, (Effect *effect)) {
    uint32_t player = FIELD(uint8_t, effect, 6) & 1u;

    if (effect->negated)
        return (uint32_t)(uintptr_t)effect & 0xffff0000u;

    uint32_t turn = TURN_OF;
    uint32_t what = ((uint32_t)(uintptr_t)effect & 0xffff0000u) | effect->id;
    uint32_t mark = ((turn != player) << 4) | 3;
    return CALL(Player_AddMark, player, what, mark) & 0xffff0000u;
}
