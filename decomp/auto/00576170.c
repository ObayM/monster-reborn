#include "../decomp.h"

/* builds a 5-bit mask from five 0x90-byte records and posts an event if more than one record is valid */
GAME_FN(0x576170, CDECLCALL, void, sub_576170, (uint32_t param_1, uint32_t param_2)) {
    uint32_t r = CALL_CDECL(0x5c3c02); /* _rand */
    uint32_t mask = param_2;
    int valid = 0;
    uint8_t *p = (uint8_t *)(0x00a55d7au + 0x0d44u * (param_1 & 1u));

    for (int i = 0; i < 5; i++) {
        uint32_t d = *(uint32_t *)(p - 6);
        uint16_t w = *(uint16_t *)p;
        if ((d & 0xfff) == 0 || (w & 2) != 0 || (w & 1) == 0) {
            mask &= ~(1u << (i & 31));
        } else {
            valid++;
        }
        p += 0x90;
    }

    if (valid > 1) {
        uint32_t id = (param_1 != 0) ? (0x8000u | 0xaeu) : 0xaeu;
        CALL_CDECL(0x5b9170, id, r, r >> 16, mask);
    }
}
