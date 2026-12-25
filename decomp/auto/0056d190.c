#include "../decomp.h"

/* removes entries whose low 12 bits are zero from a per-side (param&1) list, compacting it and decrementing the count byte */
GAME_FN(0x56d190, CDECLCALL, void, List_RemoveEmpty, (uint32_t side)) {
    uint32_t idx = side & 1;
    uint32_t off = idx * 0xd44;
    uint16_t *cntp = (uint16_t *)(Player_HandCount + off);
    uint32_t *p = (uint32_t *)(Player_Hand + off);
    int32_t i = 0;
    uint32_t w = *cntp;
    if ((w & 0xff) == 0) return;
    do {
        if ((*p & 0xfff) == 0) {
            uint32_t nw = w ^ (((w - 1) ^ w) & 0xff);
            *cntp = (uint16_t)nw;
            int32_t j = i;
            uint32_t *q = p;
            if (i < (int32_t)(nw & 0xff)) {
                do {
                    CALL(CopyWord_5675c0, q, q + 1);
                    j++;
                    q++;
                } while (j < (int32_t)(*(volatile uint8_t *)cntp));
            }
        } else {
            i++;
            p++;
        }
        w = *cntp;
    } while (i < (int32_t)(w & 0xff));
}
