#include "../decomp.h"

/* Checks slot availability across five states and performs a transition based on the low byte of the parameter. */
GAME_FN(0x5ab1a0, CDECLCALL, uint32_t, sub_5ab1a0, (uint32_t param1, uint32_t param2)) {
    uint8_t local[0x14];

    FIELD(uint16_t, local, 0x00) = (uint16_t)param2;
    FIELD(uint32_t, local, 0x06) = 0;
    FIELD(uint32_t, local, 0x0a) = 0;
    FIELD(uint32_t, local, 0x0e) = 0;
    FIELD(uint16_t, local, 0x12) = 0;
    FIELD(uint32_t, local, 0x02) = 0;
    FIELD(uint16_t, local, 0x02) = (uint16_t)(0x16u | (param1 & 1u));

    uint32_t i;
    for (i = 0; i <= 4; i++) {
        uint32_t packed = ((i & 0xffu) << 8) | (param1 & 0xffu);
        if (CALL(Unit_CheckAttack, local, packed) != 0) {
            if (CALL(CountActiveSlots_56a000, param1) != 0) {
                return 1;
            }
            if (CALL(sub_569e10, param1, i) != 0) {
                return 1;
            }
        }
    }

    if (CALL(CountActiveSlots_56a000, param1) != 0) {
        uint32_t t = (1u - (param1 & 0xffu)) & 0xffu;
        for (i = 0; i <= 4; i++) {
            uint32_t packed = ((i & 0xffu) << 8) | (t & 0xffu);
            if (CALL(Unit_CheckAttack, local, packed) != 0) {
                return 1;
            }
        }
    }

    return 0;
}
