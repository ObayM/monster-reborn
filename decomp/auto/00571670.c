#include "../cards.h"

/* moves a card to another place on the table */
GAME_FN(0x571670, CDECLCALL, uint32_t, Command_571670, (void))
{
    uint32_t player = ARG(1) & 0xff, i = ARG(1) >> 8, to_player = ARG(2) & 0xff, to = ARG(2) >> 8, step = STEP;
    uint8_t *old = PLACE(player, i), *new = PLACE(to_player, to);
    if (!step) {
        if (i > 10 || to > 10) END_COMMAND(); else NEXT_STEP();
        return player;
    }
    if (step == 1) {
        CALL(CopyWord_5675c0, &MOVING, CALL(sub_5700f0, player, i, 0));
        uint16_t from = FIELD(uint16_t, old, 6) << 14 | (i & 0x1f) << 1 | (player & 1), there = (from & 0xc000) | (to & 0x1f) << 1 | (to_player & 1);
        if (to >= 5) there &= 0xbfff;
        show_move(MOVING, from, there);
        return NEXT_STEP();
    }
    CALL(MemCopy_5bde10, new, old, 0x90);
    CALL(CopyWord_5675c0, new, &MOVING);
    CALL(MemZero_5bddf0, old, 0x90);
    GAME_VAR(uint32_t, 0xa577f0) &= ~(1u << (player * 16 + i & 31));
    FIELD(uint32_t, new, 0x8c) &= ~0x20000u;
    if (to >= 5) FIELD(uint16_t, new, 6) &= ~1;
    CALL(UnitTable_ReplaceId, i << 8 | player, to << 8 | to_player);
    return END_COMMAND();
}
