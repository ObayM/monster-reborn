#include "../decomp.h"

/* increments the 11-bit-shifted counter field (bits 11..21) of a packed entry in a global table, saturating at max */
GAME_FN(0x5bed60, CDECLCALL, void, Packed_IncField_5bed60, (uint32_t idx)) {
    uint32_t v = GAME_VAR(uint32_t, 0xa54db8 + idx * 4);
    if ((v & 0x3ff800) < 0x3ff800) {
        GAME_VAR(uint32_t, 0xa54db8 + idx * 4) = ((((v & 0xfffff800) + 0x800) ^ v) & 0x3ff800) ^ v;
    }
}
