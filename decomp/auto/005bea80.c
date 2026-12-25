#include "../decomp.h"

static uint32_t sub_5bea80_pass(uint16_t *list, uint16_t *cnt, uint32_t amask, uint32_t shift, uint32_t fmask)
{
    uint32_t flag = 0;
    int32_t i = 0;
    uint16_t *p = list;
    uint16_t *tbl = &GAME_VAR(uint16_t, Trunk_Cards);
    if (*cnt != 0) {
        do {
            uint32_t idx = *p;
            uint32_t a = CALL(CardPack_GetEntry, idx);
            uint32_t b = CALL(CardPack_GetMaskUpTo);
            uint32_t v;
            int ok = 0;
            if ((uint16_t)(a & b) != 0) {
                if (CALL(Deck_HasRoomForCopy, idx) != 0) {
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

GAME_FN(0x5bea80, CDECLCALL, uint32_t, Deck_RemoveForbidden, (void)) {
    uint32_t ret = 0;
    uint16_t *p = &GAME_VAR(uint16_t, Trunk_Cards);
    do {
        *p &= 0xc0ff;
        p++;
    } while ((uint32_t)p < 0xa54ccc);
    ret |= sub_5bea80_pass(&GAME_VAR(uint16_t, Deck_Main), &GAME_VAR(uint16_t, Deck_MainCount), 0xff00, 8, 0x300);
    ret |= sub_5bea80_pass(&GAME_VAR(uint16_t, Deck_Fusion), &GAME_VAR(uint16_t, Deck_FusionCount), 0xf000, 12, 0x3000);
    ret |= sub_5bea80_pass(&GAME_VAR(uint16_t, Deck_Side), &GAME_VAR(uint16_t, Deck_SideCount), 0xfc00, 10, 0xc00);
    return ret;
}
