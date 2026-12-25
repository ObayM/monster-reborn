#include "../decomp.h"

/* zeroes several global state blocks, sets up two slots and default 8000 values; always returns 1 */
GAME_FN(0x5b9e50, CDECLCALL, uint32_t, sub_5b9e50, (void)) {
    CALL(MemZero_5bddf0, 0xa55d60, 0x1ad4);
    CALL(MemZero_5bddf0, 0xa55040, 0x34);
    CALL(MemZero_5bddf0, 0xa582a0, 0x308);
    CALL(MemZero_5bddf0, 0xa558b4, 2);
    CALL(MemZero_5bddf0, 0xa550a0, 0x814);
    CALL(MemZero_5bddf0, 0xa55080, 0x14);
    CALL(MemZero_5bddf0, 0xa558c0, 0x48c);
    CALL(MemZero_5bddf0, 0xa57840, 0x14c);
    CALL(MemZero_5bddf0, 0xa579a0, 0x5b4);
    if (CALL(sub_44b980) == 0) {
        CALL(MemZero_5bddf0, 0xa57f60, 0x33c);
    } else {
        GAME_VAR(uint8_t, 0xa577fa) |= 0x10;
    }
    CALL(sub_569380, 0);
    CALL(sub_569380, 1);
    CALL(sub_568d80, (GAME_VAR(uint32_t, Duel_Seats) >> 3) & 1, 8);
    CALL(sub_568d80, 1 - ((GAME_VAR(uint32_t, Duel_Seats) >> 3) & 1), 8);
    GAME_VAR(uint16_t, Player_LifePoints) = 8000;
    GAME_VAR(uint16_t, 0xa56aa8) = 8000;
    return 1;
}
