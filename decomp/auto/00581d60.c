#include "../decomp.h"

/* validates a record's format/flags against global settings and a helper lookup */
GAME_FN(0x581d60, CDECLCALL, uint32_t, sub_581d60, (uint8_t *param_1)) {
    uint16_t hi = FIELD(uint16_t, param_1, 0x12);
    uint16_t lo = FIELD(uint16_t, param_1, 0x10);
    uint32_t combined = ((uint32_t)hi << 16) | lo;
    uint16_t flags = FIELD(uint16_t, param_1, 0x2);
    uint32_t global;

    if ((flags & 0xfc0) != 0x380) {
        return 0;
    }

    global = GAME_VAR(uint32_t, Battle_State);

    if ((((uint8_t)flags ^ (uint8_t)global) & 1) != 0) {
        return 0;
    }
    if ((global & 4) == 0) {
        return 0;
    }

    if (CALL(Place_CanBeTargeted, global & 1, (global >> 8) & 7) == 0) {
        return 0;
    }

    return (combined & 0xffff) != 0;
}
