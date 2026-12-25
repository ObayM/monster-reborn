#include "../decomp.h"

/* checks a 16-bit entry against a signature table and optionally returns its decoded nibble pair */
GAME_FN(0x583470, CDECLCALL, int32_t, sub_583470, (uint8_t *base, int32_t index, uint32_t *out)) {
    uint32_t off = 6u + (uint32_t)index * 2u;
    uint16_t w = FIELD(uint16_t, base, off);
    uint8_t low = (uint8_t)w;
    uint32_t hi_nib = (uint32_t)(low >> 4);
    uint32_t lo_nib = (uint32_t)(low & 0x0f);
    uint32_t high_byte = (uint32_t)(w >> 8);

    if (out != 0) {
        *out = (hi_nib << 8) | lo_nib;
    }

    uint32_t limit = (uint32_t)FIELD(uint16_t, base, 4) >> 13;
    if (index >= (int32_t)limit) {
        return 0;
    }

    uint32_t table_index = hi_nib * 0x24u + (lo_nib & 1u) * 0x351u;
    uint32_t value = FIELD(uint32_t, (void *)Place_Card, table_index * 4u);

    if ((value & 0xfffu) == 0) {
        return 0;
    }

    uint32_t calc = ((value >> 12) & 1u) + ((value >> 24) & 0x7fu) * 2u;
    return calc == high_byte ? 1 : 0;
}
