#include "../cards.h"

/* swaps two cards on the table */
GAME_FN(0x5718c0, CDECLCALL, uint32_t, Command_5718c0, (void))
{
    uint32_t player = ARG(1) & 0xff, i = ARG(1) >> 8, player2 = ARG(2) & 0xff, i2 = ARG(2) >> 8;
    uint8_t *a = PLACE(player, i), *b = PLACE(player2, i2), keep[0x90];
    switch (STEP) {
    case 0: {
        if (!ID(a) || !ID(b)) return END_COMMAND();
        CALL(MemCopy_5bde10, keep, b, 0x90);
        CALL(MemCopy_5bde10, b, a, 0x90);
        CALL(MemCopy_5bde10, a, keep, 0x90);
        FIELD(uint32_t, a, 0x8c) &= ~0x20000u;
        FIELD(uint32_t, b, 0x8c) &= ~0x20000u;
        uint32_t at = i << 8 | player, at2 = i2 << 8 | player2, spare = i2 << 8 | ((player2 + 2) & 0xff);
        CALL(UnitTable_ReplaceId, at, spare);
        CALL(UnitTable_ReplaceId, at2, at);
        CALL(UnitTable_ReplaceId, spare, at2);
        /* both places stay empty while the cards fly: their ids wait in the command */
        MOVING = (MOVING & ~0xfffu) | ID(b);
        ARG(3) = ID(a);
        CARD(a) &= ~0xfffu;
        CARD(b) &= ~0xfffu;
        return NEXT_STEP();
    }
    case 1: {
        uint16_t from = (a[6] << 8 | i) << 6 | (player & 1), to = (b[6] << 8 | i2) << 6 | (player2 & 1);
        CALL(sub_40ced0, &from, &to);
        return NEXT_STEP();
    }
    case 2:
        CARD(a) = (CARD(a) & ~0xfffu) | (ARG(3) & 0xfff);
        CARD(b) = (CARD(b) & ~0xfffu) | (MOVING & 0xfff);
    }
    return END_COMMAND();
}
