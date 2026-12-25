#include "../decomp.h"

/* Decodes a table entry and conditionally invokes Place_DestroyBy; returns zero in the low 16 bits. */
GAME_FN(0x5885a0, CDECLCALL, uint16_t, sub_5885a0, (uint8_t *base)) {
    if ((base[4] & 4) != 0) {
        return 0;
    }

    uint8_t *obj = base;
    uint32_t *out = (uint32_t *)&base;   /* the looked-up value lands in the argument slot */
    int32_t found = (int32_t)CALL(sub_583470, obj, 0, out);
    if (found == 0) {
        return 0;
    }

    uint32_t value = *out;
    uint32_t low = value & 0xff;
    uint32_t high = (value >> 8) & 0xff;
    uint32_t bit0 = value & 1;

    uint32_t offset = high * 0x90 + bit0 * 0xD44;
    uint8_t *table = (uint8_t *)&GAME_VAR(uint8_t, Place_Card);

    uint32_t field = (uint32_t)*(uint16_t *)(table + offset) & 0xfff;
    if (field == 0) {
        return 0;
    }

    uint32_t result = CALL(Card_Type, field);
    if ((result & 0xffff) != 0x15) {
        return 0;
    }

    if ((table[offset + 6] & 2) == 0) {
        return 0;
    }

    CALL(Place_DestroyBy, obj, low, high);
    return 0;
}
