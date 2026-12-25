#include "../decomp.h"

/* Scans five slots in one of two banks and triggers the callback for active, unflagged slots */
GAME_FN(0x585170, CDECLCALL, uint16_t, sub_585170, (uint8_t *param_1)) {
    uint8_t *base;
    uint32_t offset;
    uint32_t index;

    if ((FIELD(uint8_t, param_1, 4) & 0x4) != 0) {
        return 0;
    }
    if (GAME_VAR(uint8_t, Ask_RunStep) != 0x80) {
        return 0;
    }

    base = (uint8_t *)&GAME_VAR(uint8_t, Place_Card);
    offset = 0;
    index = 0;

    while (offset < 0x2d0) {
        uint32_t bank = (1u - (FIELD(uint8_t, param_1, 2) & 1u)) & 1u;
        uint32_t pos = offset + bank * 0xd44u;

        if ((FIELD(uint32_t, base + pos, 0) & 0xfffu) != 0 &&
            (FIELD(uint8_t, base + pos, 6) & 0x2u) == 0) {
            CALL(Place_TurnOverBy, (uint32_t)param_1, bank, index, 1u);
        }

        offset += 0x90u;
        index++;
    }

    return 0x7fu;
}
