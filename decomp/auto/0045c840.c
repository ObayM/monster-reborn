#include "../decomp.h"

/* removes entry idx2 (8-byte elements) from the idx-th vector, shifts the rest down, shrinks it and calls the follow-up fixup */
GAME_FN(0x45c840, CDECLCALL, uint32_t, Hand_RemoveCardPos, (uint32_t idx, uint32_t pos)) {
    uint32_t off = idx << 4;
    uint32_t dst = GAME_VAR(uint32_t, ADDR(Hand_PositionsFirst) + off) + pos * 8;
    uint32_t end = GAME_VAR(uint32_t, ADDR(Hand_PositionsLast) + off);
    uint32_t src = dst + 8;
    uint32_t newend;
    uint32_t cnt;
    if (src != end) {
        do {
            FIELD(uint32_t, dst, 0) = FIELD(uint32_t, src, 0);
            src += 8;
            FIELD(uint32_t, dst, 4) = FIELD(uint32_t, src, -4);
            dst += 8;
        } while (src != end);
    }
    newend = GAME_VAR(uint32_t, ADDR(Hand_PositionsLast) + off) - 8;
    GAME_VAR(uint32_t, ADDR(Hand_PositionsLast) + off) = newend;
    cnt = GAME_VAR(uint32_t, ADDR(Hand_CardCount) + idx * 4) - 1;
    GAME_VAR(uint32_t, ADDR(Hand_CardCount) + idx * 4) = cnt;
    return CALL(Hand_SetCardCount, idx, cnt);
}
