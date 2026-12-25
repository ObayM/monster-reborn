#include "../decomp.h"

/* remove entry idx from one of two 16-bit-count lists (side = a&1), shifting later entries down */
GAME_FN(0x569010, CDECLCALL, uint32_t, List_RemoveAt, (uint32_t side, int32_t idx, uint32_t out)) {
    uint32_t s = side & 1;
    uint16_t *hdr = (uint16_t *)(Player_HandCount + s * 0xd44);
    uint32_t *p;
    uint32_t cl;
    uint16_t nh;
    int32_t i;

    if (idx >= (int32_t)(*hdr >> 8)) {
        return 0;
    }
    p = (uint32_t *)(Player_Deck + (idx + s * 0x351) * 4);
    CALL(CopyWord_5675c0, out, p);
    cl = *hdr;
    nh = (uint16_t)((((~cl) & 0xff)) ^ ((cl & 0xff00) - 1));
    *hdr = nh;
    i = idx;
    if (i < (int32_t)(nh >> 8)) {
        do {
            CALL(CopyWord_5675c0, p, p + 1);
            i++;
            p++;
        } while (i < (int32_t)(*hdr >> 8));
    }
    return 1;
}
