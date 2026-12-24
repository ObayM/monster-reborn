#include "../decomp.h"

/* checks a bit gate and a selected flag byte, then advances or dispatches shared state */
GAME_FN(0x5a9f50, CDECLCALL, uint32_t, sub_5a9f50_5a9f50, (uint32_t param)) {
    uint32_t gate = ((uint32_t)GAME_VAR(uint8_t, 0xa54e5c) >> 1) & 3u;
    if (((gate >> (param & 31u)) & 1u) != 0) {
        return 1u;
    }

    uint32_t idx = (0xffffffffu - param) & 1u;
    if (*((uint8_t *)0xa55d69u + idx * 0xd44u) == 0) {
        return 1u;
    }

    uint32_t state = GAME_VAR(uint32_t, 0xa57810) & 0xffffu;
    uint32_t mode = state >> 9;

    if (mode == 0) {
        CALL_CDECL(0x5bf800, 0xf9u);

        uint32_t v = GAME_VAR(uint32_t, 0xa57810);
        uint32_t w = ((v & 0xfe00u) + 0x200u) ^ (v & 0x1ffu);
        GAME_VAR(uint16_t, 0xa57810) = (uint16_t)w;
        return 0u;
    }

    if (mode == 1) {
        CALL_CDECL(0x40c940, 1u - param, 2u, 0xffffffffu, 0xdu);

        uint32_t v = GAME_VAR(uint32_t, 0xa57810);
        uint32_t w = ((v & 0xfe00u) + 0x200u) ^ (v & 0x1ffu);
        GAME_VAR(uint16_t, 0xa57810) = (uint16_t)w;
        return 0u;
    }

    return 1u;
}
