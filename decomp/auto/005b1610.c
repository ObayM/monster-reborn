#include "../decomp.h"

/* zeroes the listed 0x90-byte slots in the two-sided table, then merges 12 bits into one side's slot header and sets its flag bits */
GAME_FN(0x5b1610, CDECLCALL, uint32_t, Slot_Update, (uint32_t a, uint32_t bits, int32_t count, uint8_t *list)) {
    uint8_t *base = &GAME_VAR(uint8_t, Place_Card);
    if (count > 0) {
        do {
            uint8_t *slot = base + (uint32_t)list[1] * 0x90u + (uint32_t)(list[0] & 1u) * 0xd44u;
            CALL(MemZero_5bddf0, slot, 0x90);
            list += 2;
            count--;
        } while (count != 0);
    }
    uint32_t idx = CALL(Field_FindFreeZone, a);
    uint8_t *p = base + idx * 0x90u + (a & 1u) * 0xd44u;
    uint32_t v = *(uint32_t *)p;
    *(uint32_t *)p = ((v ^ bits) & 0xfffu) ^ v;
    uint16_t w = *(uint16_t *)(p + 6);
    *(uint16_t *)(p + 6) = (uint16_t)((w & 0xfffeu) | 2u);
    return idx;
}
