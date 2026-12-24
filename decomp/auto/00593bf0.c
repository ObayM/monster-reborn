#include "../decomp.h"

/* Processes a 16-bit state field on an object, advancing a small global state machine */
GAME_FN(0x593bf0, CDECLCALL, uint32_t, sub_593bf0_593bf0, (uint8_t *param)) {
    uint8_t sel = GAME_VAR(uint8_t, 0xa54e5c);
    uint32_t table = ((uint32_t)sel >> 1) & 3u;
    uint32_t bit_index = (uint32_t)(FIELD(uint16_t, param, 2) & 1);
    uint32_t selected = (table >> (bit_index & 31u)) & 1u;

    if (selected != 0) {
        CALL_CDECL(0x592a50, param, 0u);
        return 1;
    }

    uint8_t state = (uint8_t)GAME_VAR(uint16_t, 0xa55c8e);

    if (state != 0) {
        if (state != 1) {
            return 1;
        }

        uint16_t value = (uint16_t)((FIELD(uint16_t, param, 2) & 1u) ^
                                    GAME_VAR(uint16_t, 0xa558b4));
        CALL_CDECL(0x592a50, param, (uint32_t)value);

        uint8_t al = (uint8_t)GAME_VAR(uint16_t, 0xa55c8e);
        uint8_t toggle = (uint8_t)((uint8_t)(al + 1u) ^ al);
        GAME_VAR(uint16_t, 0xa55c8e) =
            (uint16_t)(GAME_VAR(uint16_t, 0xa55c8e) ^ (uint16_t)toggle);
        return 0;
    }

    FIELD(uint16_t, param, 4) &= 0x1fffu;
    CALL_CDECL(0x5bf800, 0x67u);
    CALL_CDECL(0x5bf9a0, 2u, 0u);

    uint8_t al = (uint8_t)GAME_VAR(uint16_t, 0xa55c8e);
    uint8_t toggle = (uint8_t)((uint8_t)(al + 1u) ^ al);
    GAME_VAR(uint16_t, 0xa55c8e) =
        (uint16_t)(GAME_VAR(uint16_t, 0xa55c8e) ^ (uint16_t)toggle);
    return 0;
}
