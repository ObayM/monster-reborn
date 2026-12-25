#include "../decomp.h"

/* per-player command handler: advances the state in the top 7 bits of the word at 0xa57810 */
GAME_FN(0x5a90e0, CDECLCALL, uint32_t, sub_5a90e0, (uint32_t p1, uint32_t p2, uint32_t p3, uint32_t p4)) {
    uint32_t edx;
    uint32_t st;
    uint32_t v;

    if (GAME_VAR(uint8_t, Player_HandCount + (p1 & 1) * 3396) == 0) {
        return 1;
    }
    edx = GAME_VAR(uint32_t, 0xa57810);
    st = (edx & 0xffff) >> 9;
    if (st == 0) {
        v = GAME_VAR(uint32_t, 0xa55d3c);
        v ^= (v ^ p2) & 0xff;
        GAME_VAR(uint32_t, 0xa55d3c) = v;
    } else {
        uint32_t t;
        if (st != 1) {
            return 1;
        }
        t = (GAME_VAR(uint8_t, Duel_Seats) >> 1) & 3;
        if (((t >> (p1 & 31)) & 1) == 0) {
            CALL(sub_5bdbd0, p1, 0xb, 0);
            CALL(sub_5bf800, 0xeb);
            CALL(SetGlobalPair_5bf9a0, 8, 0);
            edx = GAME_VAR(uint32_t, 0xa57810);
        } else if (GAME_VAR(uint8_t, 0xa55d3c) != 0) {
            uint32_t r = CALL(Field_FindFirstValid, p1, p3, 0, 0);
            CALL(sub_575970, p1, r, p4);
            v = GAME_VAR(uint32_t, 0xa55d3c);
            v ^= ((v - 1) ^ v) & 0xff;
            GAME_VAR(uint32_t, 0xa55d3c) = v;
            return 0;
        }
    }
    GAME_VAR(uint16_t, 0xa57810) = (uint16_t)(((edx & 0xfe00) + 0x200) ^ (edx & 0x1ff));
    return 0;
}
