#include "../decomp.h"

/* Looks up the first 16-bit value in a per-row table whose flag low nibble is 5; returns 0xffff if none. */
GAME_FN(0x56d560, CDECLCALL, uint32_t, Table_Lookup_56d560, (uint32_t param1, uint32_t param2)) {
    uint32_t b = param1 & 1u;
    uint32_t t = param2 * 0x90u + b * 0xd44u;
    int32_t count = (int32_t)*(volatile uint16_t *)(t + 0x00a55d7eu);

    if (count > 0) {
        uint32_t p = t + Place_LinkKind;
        int32_t i = 0;
        do {
            uint8_t flag = *(volatile uint8_t *)p;
            uint16_t value = *(volatile uint16_t *)(p - 0x40u);
            if ((flag & 0x0fu) == 5u) {
                return (t & 0xffff0000u) | (uint32_t)value;
            }
            ++i;
            p += 2u;
        } while (i < count);
    }
    return (t & 0xffff0000u) | 0xffffu;
}
