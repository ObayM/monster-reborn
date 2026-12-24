#include "../decomp.h"

/* scans 5 card slots, picks the highest-scoring valid one (or first valid as fallback) */
GAME_FN(0x5b0150, CDECLCALL, int32_t, SelectCard_5b0150, (uint16_t *param_1, uint32_t param_2, int32_t param_3, int32_t param_4)) {
    uint8_t *base = (uint8_t *)0xa55d74;
    int32_t best_score = -1;
    int32_t best_idx = -1;
    int32_t i;
    uint32_t off;

    for (i = 0, off = 0; off < 0x2d0; off += 0x90, i++) {
        uint32_t idx;
        int32_t score;
        uint32_t id;

        if (i == param_3)
            continue;
        idx = off + (param_2 & 1) * 0xd44;
        if ((FIELD(uint32_t, base, idx) & 0xfff) == 0)
            continue;
        if ((FIELD(uint8_t, base, idx + 6) & 2) == 0)
            continue;
        if (CALL_CDECL(0x57a470, (uint32_t)(uintptr_t)param_1,
                       (((uint32_t)i & 0xff) << 8) | (param_2 & 0xff)) == 0)
            continue;
        score = (int32_t)CALL_CDECL(0x56f690, param_2, (uint32_t)i);
        if (CALL_CDECL(0x56db30, param_2, (uint32_t)i, 0x403) != 0)
            continue;
        if (CALL_CDECL(0x56b7d0, param_2, (uint32_t)i, 1) == 0)
            continue;
        id = CALL_CDECL(0x4022e0, (uint32_t)(FIELD(uint16_t, base, idx) & 0xfff)) & 0xffff;
        if ((int32_t)id > 0x1ec) {
            if (id == 0x547)
                score = -1;
        } else if (id == 0x1ec) {
            score += 0x1f4;
        } else if (id == 0x51 || id == 0x186) {
            if ((CALL_CDECL(0x4022e0, (uint32_t)*param_1) & 0xffff) == 0x291)
                return i;
        }
        if (best_score < score) {
            best_score = score;
            best_idx = i;
        }
    }

    if (param_4 != 0 && best_idx == -1) {
        for (i = 0, off = 0; off < 0x2d0; off += 0x90, i++) {
            uint32_t idx;

            if (i == param_3)
                continue;
            idx = off + (param_2 & 1) * 0xd44;
            if ((FIELD(uint32_t, base, idx) & 0xfff) == 0)
                continue;
            if ((FIELD(uint8_t, base, idx + 6) & 2) == 0)
                continue;
            if (CALL_CDECL(0x57a470, (uint32_t)(uintptr_t)param_1,
                           (((uint32_t)i & 0xff) << 8) | (param_2 & 0xff)) != 0)
                return i;
        }
    }
    return best_idx;
}
