#include "../decomp.h"

/* walks two 0x6a2-ushort tables, calling sub_5695e0 for empty cells and decrementing the 4-bit counter of cells with type 3 or 0xc */
GAME_FN(0x56aea0, CDECLCALL, void, sub_56aea0, (void)) {
    uint32_t c;
    for (c = 0; c < 2; c++) {
        uint32_t b = c & 1;
        int32_t k = 0;
        int32_t i = 0;
        uint8_t *p = (uint8_t *)(Place_LinkCount + b * 3396u);
        do {
            if ((*(uint16_t *)(p - 0xa) & 0xfff) != 0 || k == 0x318) {
                int32_t j = (int32_t)(uint32_t)*(uint16_t *)p - 1;
                if (j >= 0) {
                    uint16_t *e = (uint16_t *)(Place_LinkKind + (uint32_t)(k + (int32_t)(b * 1698u) + j) * 2u);
                    do {
                        uint32_t t = *(uint8_t *)e & 0xf;
                        if (t == 0) {
                            CALL(Place_RemoveLink, c, (uint32_t)i, (uint32_t)j);
                        } else if (t == 3 || t == 0xc) {
                            uint32_t w = *e;
                            uint32_t n = (w >> 4) & 0xf;
                            if (n == 0) {
                                CALL(Place_RemoveLink, c, (uint32_t)i, (uint32_t)j);
                            } else {
                                *e = (uint16_t)(((n + 0xfff) << 4) | (w & 0xff0f));
                            }
                        }
                        j--;
                        e--;
                    } while (j >= 0);
                }
            }
            k += 0x48;
            i++;
            p += 0x90;
        } while (k <= 0x318);
    }
}
