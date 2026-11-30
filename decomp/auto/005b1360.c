#include "../decomp.h"

/* scans the current player's card list, picks the best-scoring candidate index (or -1) */
GAME_FN(0x5b1360, CDECLCALL, int32_t, sub_5b1360_5b1360, (uint32_t param_1, int32_t param_2)) {
    uint32_t pl = param_1;
    int32_t best = -1;
    int32_t bestScore = (int32_t)CALL_CDECL(0x5b08b0, pl);
    uint32_t bestSub = (GAME_VAR(uint8_t, 0xa579aa) >> 3) & 7;
    uint32_t off = (pl & 1) * 0xd44;
    int32_t idx = 0;
    uint32_t buf[4];
    uint32_t *pp;

    if (GAME_VAR(uint8_t, 0xa55d68 + off) == 0)
        return -1;
    pp = (uint32_t *)(0xa56434 + off);
    do {
        uint32_t card = *(uint16_t *)pp & 0xfff;
        if (CALL_CDECL(0x5aab90, pl, card) != 0) {
            uint32_t id = CALL_CDECL(0x4022e0, card);
            if (CALL_CDECL(0x5ae3e0, pl, 2, id) == 0 && CALL_CDECL(0x5ae220, card) == 0) {
                uint32_t mode = 0;
                uint32_t t = CALL_CDECL(0x4026c0, card) & 0xffff;
                int go = 0;
                if (t >= 1 && t <= 4) {
                    if (param_2 != 1) go = 1;
                } else if (t == 5 || t == 6) {
                    if (param_2 != 0) {
                        uint16_t r = (uint16_t)CALL_CDECL(0x5aece0, pl, 0xffffffff, card, 0);
                        FIELD(uint16_t, &param_1, 0) = r;
                        if (r != 0xffff) { mode = 1; go = 1; }
                    }
                } else {
                    if (param_2 != 0) {
                        uint16_t r = (uint16_t)CALL_CDECL(0x5aece0, pl, 0xffffffff, card, 0);
                        uint16_t r2;
                        FIELD(uint16_t, &param_1, 0) = r;
                        r2 = (uint16_t)CALL_CDECL(0x5aece0, pl, param_1 & 0xffff, card, 0);
                        FIELD(uint16_t, &param_1, 2) = r2;
                        if (r2 != 0xffff) { mode = 2; go = 1; }
                    }
                }
                if (go) {
                    uint32_t ret;
                    int32_t score;
                    uint32_t v;
                    int upd = 0;
                    CALL_CDECL(0x5b08e0, pl);
                    CALL_CDECL(0x5b09c0, pl);
                    ret = CALL_CDECL(0x5b1610, pl, card, mode, &param_1);
                    CALL_CDECL(0x56dd30, pl, ret, buf);
                    score = (int32_t)CALL_CDECL(0x5b0a50, pl);
                    v = CALL_CDECL(0x569d50, pl);
                    GAME_VAR(uint16_t, 0xa579aa) = (uint16_t)(((v & 7) << 6) | (GAME_VAR(uint16_t, 0xa579aa) & 0xfe3f));
                    v = CALL_CDECL(0x569d50, 1 - pl);
                    GAME_VAR(uint16_t, 0xa579aa) = (uint16_t)(((v & 7) << 9) | (GAME_VAR(uint16_t, 0xa579aa) & 0xf1ff));
                    CALL_CDECL(0x5b0950, pl);
                    if ((int32_t)buf[1] >= 900 &&
                        ((uint32_t)GAME_VAR(uint16_t, 0xa579ac) & (1u << (ret & 31))) != 0) {
                        if (score > bestScore) upd = 1;
                        else if (score == bestScore &&
                                 (int32_t)bestSub < (int32_t)((GAME_VAR(uint8_t, 0xa579aa) >> 3) & 7) &&
                                 (GAME_VAR(uint32_t, 0xa579aa) & 0x1c0) != 0) upd = 1;
                        if (upd) {
                            bestScore = score;
                            best = idx;
                            bestSub = (GAME_VAR(uint8_t, 0xa579aa) >> 3) & 7;
                        }
                    }
                }
            }
        }
        idx++;
        pp++;
    } while (idx < (int32_t)GAME_VAR(uint8_t, 0xa55d68 + off));
    return best;
}
