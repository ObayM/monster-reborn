#include "../decomp.h"

/* looks up a card id in a table of (id, value) u16 pairs; returns the value, 1 if the value is 0 and the flag is clear, or 3 if not found */
GAME_FN(0x5be190, CDECLCALL, uint32_t, Card_LookupTable_5be190, (uint32_t idx)) {
    uint32_t id = CALL_CDECL(0x4022e0, idx) & 0xffff;
    uint32_t i = 0;
    uint32_t p = 0x5efbcc;
    for (;;) {
        if (id == (uint32_t)FIELD(uint16_t, (void *)p, 0)) {
            break;
        }
        p += 4;
        i++;
        if (!((int32_t)p < 0x5efc64)) {
            return 3;
        }
    }
    if (GAME_VAR(uint8_t, 0xa54dae) == 0 && FIELD(uint16_t, (void *)0x5efbce, i * 4) == 0) {
        return 1;
    }
    return FIELD(uint16_t, (void *)0x5efbce, i * 4);
}
