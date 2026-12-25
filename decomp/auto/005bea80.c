#include "../decomp.h"

static uint32_t sub_5bea80_pass(uint16_t *list, uint16_t *cnt, uint32_t amask, uint32_t shift, uint32_t fmask)
{
    uint32_t flag = 0;
    int32_t i = 0;
    uint16_t *p = list;
    uint16_t *tbl = &GAME_VAR(uint16_t, 0xa53ccc);
    if (*cnt != 0) {
        do {
            uint32_t idx = *p;
            uint32_t a = CALL(CardPack_GetEntry, idx);
            uint32_t b = CALL(sub_5bea60);
            uint32_t v;
            int ok = 0;
            if ((uint16_t)(a & b) != 0) {
                if (CALL(Card_LinkedCheck, idx) != 0) {
                    v = tbl[idx];
                    if (((v >> shift) & 3) < (v & 0xff)) {
                        ok = 1;
                        tbl[idx] = (uint16_t)(((((v & amask) + (1u << shift)) ^ v) & fmask) ^ v);
                    }
                }
            }
            if (!ok) {
                *cnt = (uint16_t)(*cnt - 1);
                flag = 1;
                i--;
                *p = list[*cnt];
                p--;
            }
            i++;
            p++;
        } while (i < (int32_t)*cnt);
    }
    return flag;
}

/* adjusts per-card usage counts in three lists, pruning entries that fail checks; returns 1 if any pruned */
GAME_FN(0x5bea80, CDECLCALL, uint32_t, sub_5bea80, (void)) {
    uint32_t ret = 0;
    uint16_t *p = &GAME_VAR(uint16_t, 0xa53ccc);
    do {
        *p &= 0xc0ff;
        p++;
    } while ((uint32_t)p < 0xa54ccc);
    ret |= sub_5bea80_pass(&GAME_VAR(uint16_t, 0xa54e60), &GAME_VAR(uint16_t, 0xa54f3c), 0xff00, 8, 0x300);
    ret |= sub_5bea80_pass(&GAME_VAR(uint16_t, 0xa54f1e), &GAME_VAR(uint16_t, 0xa54f40), 0xf000, 12, 0x3000);
    ret |= sub_5bea80_pass(&GAME_VAR(uint16_t, 0xa54f00), &GAME_VAR(uint16_t, 0xa54f3e), 0xfc00, 10, 0xc00);
    return ret;
}
