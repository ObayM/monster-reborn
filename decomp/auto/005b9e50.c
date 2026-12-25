#include "../decomp.h"

GAME_FN(0x5b9e50, CDECLCALL, uint32_t, Duel_Reset, (void)) {
    CALL(MemZero, 0xa55d60, 0x1ad4);
    CALL(MemZero, 0xa55040, 0x34);
    CALL(MemZero, 0xa582a0, 0x308);
    CALL(MemZero, 0xa558b4, 2);
    CALL(MemZero, 0xa550a0, 0x814);
    CALL(MemZero, 0xa55080, 0x14);
    CALL(MemZero, 0xa558c0, 0x48c);
    CALL(MemZero, 0xa57840, 0x14c);
    CALL(MemZero, 0xa579a0, 0x5b4);
    if (CALL(Duel_IsNetGame) == 0) {
        CALL(MemZero, 0xa57f60, 0x33c);
    } else {
        GAME_VAR(uint8_t, Duel_Phase) |= 0x10;
    }
    CALL(Deck_PutAllCards, 0);
    CALL(Deck_PutAllCards, 1);
    CALL(Deck_Shuffle, (GAME_VAR(uint32_t, Duel_Seats) >> 3) & 1, 8);
    CALL(Deck_Shuffle, 1 - ((GAME_VAR(uint32_t, Duel_Seats) >> 3) & 1), 8);
    GAME_VAR(uint16_t, Player_LifePoints) = 8000;
    GAME_VAR(uint16_t, 0xa56aa8) = 8000;
    return 1;
}
