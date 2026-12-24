#include "../decomp.h"

/* tries the object against a table of mode values, updating fields each round; reports an error if any trial succeeds */
GAME_FN(0x5ba880, CDECLCALL, void, sub_5ba880, (uint16_t *p, uint32_t a2, uint32_t a3)) {
    uint32_t flags = GAME_VAR(uint32_t, 0xa55c94);
    if ((flags & 0x7f00) == 0) {
        if (CALL_CDECL(0x59dd90, p, a2, a3) == 0)
            return;
    } else {
        int i = 0;
        if (((flags >> 8) & 0x7f) == 0)
            return;
        for (;;) {
            uint8_t b = *((const uint8_t *)&GAME_VAR(uint32_t, 0xa55c94) + 2 + i);
            uint16_t w = p[1]; /* offset 0x02 */
            p[1] = (uint16_t)(((uint32_t)(b & 0x3f) << 6) | (w & 0xf03f));
            const uint8_t *tbl = (const uint8_t *)0xa55ca8 + i * 4;
            p[8] = *(const uint16_t *)tbl;        /* offset 0x10 */
            p[9] = *(const uint16_t *)(tbl + 2);  /* offset 0x12 */
            if (CALL_CDECL(0x59dd90, p, a2, a3) != 0)
                break;
            i++;
            if (!(i < (int)((GAME_VAR(uint32_t, 0xa55c94) >> 8) & 0x7f)))
                return;
        }
    }
    if (GAME_VAR(uint8_t, 0xa55cea) & 0x80)
        CALL_CDECL(0x5bd090, 0xf056, p, 0x14);
    else
        CALL_CDECL(0x5bd090, 0xf053, p, 0x14);
}
