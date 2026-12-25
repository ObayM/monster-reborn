#include "../decomp.h"

/* Validates a unit/side pair using lookup helpers and two data tables. */
GAME_FN(0x57a790, CDECLCALL, uint32_t, sub_57a790, (uint32_t param_1, uint32_t param_2)) {
    uint32_t low = param_2 & 0xff;
    uint32_t high = (param_2 >> 8) & 0xff;
    uint32_t first_result = CALL(Monster_Race, low, high);
    uint32_t parity;
    uint32_t offset;

    (void)param_1;

    if (high >= 5) {
        return 0;
    }

    parity = low & 1;
    offset = high * 0x90 + parity * 0xd44;

    if ((FIELD(uint32_t, (uint8_t *)Place_Card, offset) & 0xfff) == 0) {
        return 0;
    }
    if ((FIELD(uint8_t, (uint8_t *)Place_Flags, offset) & 2) == 0) {
        return 0;
    }
    if (CALL(Place_CanBeTargeted, low, high) == 0) {
        return 0;
    }

    return (uint16_t)first_result == 1;
}
