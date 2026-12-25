#include "../decomp.h"

/* how many cards of this kind on the table work on this one */
GAME_FN(0x56d790, CDECLCALL, int32_t, Place_CountAttached, (uint32_t side, int32_t slot, int32_t id)) {
    uint32_t s = side & 1;
    int32_t count = 0;
    int32_t i = 0;
    uint32_t base = (uint32_t)slot * 0x90 + s * 0xd44;
    if (FIELD(uint16_t, (uint8_t *)ADDR(Place_LinkCount), base) == 0)
        return 0;
    uint8_t *p = (uint8_t *)(base + 0xa55dc0);
    do {
        uint32_t t = *p & 0xf;
        if (t == 1 || t == 2 || (t >= 6 && t <= 8)) {
            uint16_t w = FIELD(uint16_t, p, -0x40);
            uint32_t a = (uint32_t)(w & 1);
            uint32_t b = (uint32_t)(w >> 8);
            uint32_t off = a * 0xd44 + b * 0x90;
            uint32_t cid = FIELD(uint16_t, (uint8_t *)ADDR(Place_Card), off) & 0xfff;
            uint32_t r = CALL(Card_Kind, cid);
            if ((uint16_t)r == (uint16_t)id && (FIELD(uint8_t, (uint8_t *)ADDR(Place_State), off) & 0x20) == 0) {
                uint32_t d = FIELD(uint32_t, (uint8_t *)ADDR(Place_Card), off);
                uint32_t arg2 = ((d >> 12) & 1) + ((d >> 24) & 0x7f) * 2;
                if (CALL(Card_IsProhibited, cid, arg2) == 0)
                    count++;
            }
        }
        i++;
        p += 2;
    } while (i < (int32_t)FIELD(uint16_t, (uint8_t *)ADDR(Place_LinkCount), base));
    return count;
}
