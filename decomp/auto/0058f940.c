#include "../decomp.h"

/* Scans five slot records and forwards set flags to sub_576940, returning zero. */
GAME_FN(0x58f940, CDECLCALL, uint16_t, sub_58f940, (uint8_t *param)) {
    uint32_t mask = 0;
    uint32_t esi = 0;
    uint32_t i = 0;

    if ((FIELD(uint8_t, param, 4) & 4u) != 0) {
        return 0;
    }

    do {
        uint32_t b = FIELD(uint8_t, param, 2) & 1u;
        uint32_t idx = esi + 0xd44u * (1u - b);
        uint32_t word = GAME_VAR(uint16_t, 0xa55d74u + idx);
        uint8_t flags = GAME_VAR(uint8_t, 0xa55d7au + idx);

        if ((flags & 2u) != 0) {
            uint32_t r = CALL_CDECL(0x4026c0, word & 0xfffu);
            if ((r & 0xffffu) == 4u) {
                uint32_t b2 = FIELD(uint8_t, param, 2) & 1u;
                uint32_t shift = (i + 0x10u - (b2 << 4)) & 31u;
                mask |= 1u << shift;
            }
        }

        esi += 0x90u;
        ++i;
    } while ((int32_t)esi < 0x2d0);

    CALL_CDECL(0x576940, param, mask);
    return 0;
}
