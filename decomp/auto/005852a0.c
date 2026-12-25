#include "../decomp.h"

/* Checks a flag byte and scans five table entries, invoking Place_TurnOverBy on matching entries. */
GAME_FN(0x5852a0, CDECLCALL, uint16_t, sub_5852a0, (uint8_t *p)) {
    uint32_t esi;
    int32_t ebp;
    uint8_t *const table = (uint8_t *)Place_Card;
    uint8_t *const flags = (uint8_t *)Place_Flags;

    if ((p[4] & 4) != 0) {
        return 0;
    }

    ebp = 0;
    esi = 0;
    do {
        uint32_t ecx;
        uint32_t sel;
        uint32_t edx;
        uint32_t off;

        ecx = (uint32_t)(p[2] & 1);
        ecx = (uint32_t)(0 - ecx);
        sel = (ecx - 1) & 1;

        edx = sel;
        edx = edx + edx * 2;
        edx = edx + edx * 8;
        edx <<= 1;
        edx -= sel;
        edx <<= 4;
        edx += sel;

        off = esi + edx * 4;

        if ((FIELD(uint32_t, table, off) & 0xfff) != 0 &&
            (FIELD(uint8_t, flags, off) & 2) == 0) {
            CALL(Place_TurnOverBy, p, ecx + 1, (uint32_t)ebp, 1);
        }

        esi += 0x90;
        ebp++;
    } while ((int32_t)esi < 0x2d0);

    return 0;
}
