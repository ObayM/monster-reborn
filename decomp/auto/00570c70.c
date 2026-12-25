#include "../decomp.h"

/* searches one of two per-bank card tables for the entry whose card ID (0x443) and
   sub-index match; returns the 1-based entry index or 0 */
GAME_FN(0x570c70, CDECLCALL, int32_t, sub_570c70, (uint32_t param_1, uint32_t param_2)) {
    uint32_t bank = param_1 & 1;
    uint32_t base = bank * 0xd44;
    uint8_t *p = (uint8_t *)(Player_MarkKind + base);
    uint16_t key = (uint16_t)param_2;
    int32_t i = 0;

    if (*(uint16_t *)(Player_MarkCount + base) == 0) {
        return 0;
    }

    for (;;) {
        if ((p[0] & 0xf) == 3) {
            uint16_t id = (uint16_t)CALL(Card_FromKind, 0x443);
            if (*(uint16_t *)(p - 0x40) == id) {
                uint16_t v = (uint16_t)p[1];
                if (v == key) {
                    return i + 1;
                }
            }
        }
        i++;
        uint16_t count = *(uint16_t *)(Player_MarkCount + base);
        p += 2;
        if (!(i < (int32_t)count)) {
            break;
        }
    }
    return 0;
}
