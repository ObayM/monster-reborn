#include "../decomp.h"

typedef struct {
    int32_t f0; /* 0x00 */
    int32_t f1; /* 0x04 */
    int32_t f2; /* 0x08 */
} EvalOut_5b3d80;
_Static_assert(offsetof(EvalOut_5b3d80, f0) == 0, "f0");
_Static_assert(offsetof(EvalOut_5b3d80, f1) == 4, "f1");
_Static_assert(offsetof(EvalOut_5b3d80, f2) == 8, "f2");

/* scans five candidate slots and returns the best matching slot index */
GAME_FN(0x5b3d80, CDECLCALL, int32_t, sub_5b3d80,
        (uint16_t *param_1, uint32_t param_2, int32_t param_3, int32_t param_4, int32_t param_5)) {
    int32_t cardIdx = (int32_t)CALL(Card_FindIndex, (uint32_t)(*param_1));
    int32_t bestVal = -1;
    int32_t bestIndex = -1;
    int32_t off = 0;
    int32_t idx = 0;
    EvalOut_5b3d80 out;
    uint32_t bankWords = (param_2 & 1u) * 849u; /* 0xd44 / 4 */
    uint32_t *chk = &GAME_VAR(uint32_t, Place_Card);
    uint32_t *tbl = &GAME_VAR(uint32_t, 0x5ed0b0);

    for (; off < 0x2d0; off += 0x90, idx++) {
        uint32_t mask;
        int32_t val;

        if (idx == param_5) continue;

        mask = chk[bankWords + (uint32_t)off / 4u];
        if ((mask & 0xfffu) == 0) continue;

        if (cardIdx >= 0) {
            uint32_t fn = tbl[(uint32_t)cardIdx * 6u];
            if (fn != 0) {
                uint32_t comb = ((uint32_t)(idx & 0xff) << 8) | (param_2 & 0xffu);
                if (CALL_CDECL(fn, (uint32_t)(uintptr_t)param_1, comb) == 0) continue;
            }
        }

        CALL(Monster_CalcStats, param_2, (uint32_t)idx, (uint32_t)(uintptr_t)&out);

        if (param_3 != 0) {
            val = out.f1;
            if (param_4 != 0) {
                if (out.f2 < out.f1) val = out.f1;
                else val = out.f2;
            }
        } else {
            val = (param_4 != 0) ? out.f2 : 0;
        }

        if (bestVal < 0) {
            bestVal = val;
            bestIndex = idx;
        } else {
            int better = 0;
            if (param_3 > 0 && val > bestVal) better = 1;
            if (param_3 < 0 && val < bestVal) better = 1;
            if (param_4 > 0 && val > bestVal) better = 1;
            if (param_4 < 0 && val < bestVal) better = 1;
            if (better) {
                bestVal = val;
                bestIndex = idx;
            }
        }
    }
    return bestIndex;
}
