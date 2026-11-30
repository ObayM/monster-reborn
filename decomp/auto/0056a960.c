#include "../decomp.h"

/* counts active entries in one side's 11-slot table, optionally only those whose card id matches */
GAME_FN(0x56a960, CDECLCALL, int32_t, Field_CountMatching_56a960, (uint32_t unused, uint32_t side, int32_t want)) {
    int32_t count = 0;
    int32_t n = 11;
    uint8_t *p = (uint8_t *)(0xa55d7a + (side & 1) * 0xd44);
    uint16_t w = (uint16_t)want;
    do {
        uint32_t id = *(uint16_t *)(p - 6) & 0xfff;
        if (id != 0) {
            uint16_t flags = *(uint16_t *)p;
            if ((flags & 2) == 0 && (p[0x86] & 0x20) == 0 && (flags & 0x400) != 0) {
                if (w == 0 || (uint16_t)CALL_CDECL(0x4022e0, id) == w) {
                    count++;
                }
            }
        }
        p += 0x90;
        n--;
    } while (n != 0);
    return count;
}
