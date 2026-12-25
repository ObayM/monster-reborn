#include "../decomp.h"

/* checks whether a count derived from an internal buffer plus param_3 fits a per-mode table limit */
GAME_FN(0x4679b0, THISCALL, uint8_t, DeckTable_HasRoom, (uint8_t *self, int32_t param_2, int32_t param_3)) {
    if (param_2 == -1) {
        return 0;
    }
    if (param_2 == 3) {
        return 1;
    }
    uint32_t off = ((uint32_t)(param_2 + 2)) << 4;
    uint32_t begin = FIELD(uint32_t, self + off, 4);
    int32_t cnt;
    if (begin == 0) {
        cnt = 0;
    } else {
        cnt = (int32_t)(FIELD(uint32_t, self + off, 8) - begin) >> 4;
    }
    uint32_t mode = FIELD(uint32_t, self, 0x8ec);
    uint32_t t = (uint32_t)param_2 + mode * 2;
    uint32_t idx = mode + t;
    uint32_t total = (uint32_t)cnt + (uint32_t)param_3;
    int32_t *tbl = &GAME_VAR(int32_t, ADDR(DeckTable_RowLimits));
    uint32_t le = (uint32_t)((int32_t)total <= tbl[idx]);
    return (total & ~0xffu) | le;
}
