#include "../decomp.h"

/* counts valid cards of a given id on one side's field that are not flagged and pass check 0x56b440 */
GAME_FN(0x56d790, CDECLCALL, int32_t, sub_56d790_56d790, (uint32_t side, int32_t slot, int32_t id)) {
    uint32_t s = side & 1;
    int32_t count = 0;
    int32_t i = 0;
    uint32_t base = (uint32_t)slot * 0x90 + s * 0xd44;
    if (FIELD(uint16_t, (uint8_t *)0xa55d7e, base) == 0)
        return 0;
    uint8_t *p = (uint8_t *)(base + 0xa55dc0);
    do {
        uint32_t t = *p & 0xf;
        if (t == 1 || t == 2 || (t >= 6 && t <= 8)) {
            uint16_t w = FIELD(uint16_t, p, -0x40);
            uint32_t a = (uint32_t)(w & 1);
            uint32_t b = (uint32_t)(w >> 8);
            uint32_t off = a * 0xd44 + b * 0x90;
            uint32_t cid = FIELD(uint16_t, (uint8_t *)0xa55d74, off) & 0xfff;
            uint32_t r = CALL_CDECL(0x4022e0, cid);
            if ((uint16_t)r == (uint16_t)id && (FIELD(uint8_t, (uint8_t *)0xa55e00, off) & 0x20) == 0) {
                uint32_t d = FIELD(uint32_t, (uint8_t *)0xa55d74, off);
                uint32_t arg2 = ((d >> 12) & 1) + ((d >> 24) & 0x7f) * 2;
                if (CALL_CDECL(0x56b440, cid, arg2) == 0)
                    count++;
            }
        }
        i++;
        p += 2;
    } while (i < (int32_t)FIELD(uint16_t, (uint8_t *)0xa55d7e, base));
    return count;
}
