#include "../decomp.h"

/* Checks per-side indexed flags and toggles state via game helpers */
GAME_FN(0x589480, CDECLCALL, uint32_t, sub_589480, (uint8_t *param_1)) {
    if ((FIELD(uint8_t, param_1, 4) & 4) != 0) {
        return (uint32_t)(uintptr_t)param_1 & 0xFFFF0000u;
    }

    int32_t tmp[22];
    uint32_t outer;

    outer = 0;
    do {
        uint32_t side;
        if (outer == 0) {
            side = 1u - (FIELD(uint8_t, param_1, 2) & 1u);
        } else {
            side = FIELD(uint8_t, param_1, 2) & 1u;
        }

        uint32_t idx = 0;
        uint32_t off = 0;
        int32_t *elem = &tmp[side * 11u];
        do {
            uint16_t w0 = FIELD(uint16_t, param_1, 0);
            *elem = 0;
            int16_t r = (int16_t)CALL_CDECL(0x004022e0, (uint32_t)w0);
            uint32_t baseOff = off + side * 0xD44u;
            if ( ((r != (int16_t)0x49f) || (side != (FIELD(uint8_t, param_1, 2) & 1u)))
                 && ((*(const uint32_t *)(uintptr_t)(0x00A55D74u + baseOff) & 0xFFFu) != 0u)
                 && ((*(const uint8_t *)(uintptr_t)(0x00A55D7Au + baseOff) & 2u) == 0u) ) {
                *elem = 1;
                CALL_CDECL(0x00575160, side, idx, 1u);
                CALL_CDECL(0x005B9170, (side != 0u) ? 0x80F1u : 0x00F1u, 0x0Fu, 0u, 0u);
            }
            off += 0x90u;
            idx++;
            elem++;
        } while (off < 0x5A1u);
        outer++;
    } while (outer < 2u);

    {
        uint16_t w1 = FIELD(uint16_t, param_1, 2);
        uint32_t arg = (((uint32_t)w1 << 15) & 0xFFFFu) | 0x00F1u;
        CALL_CDECL(0x005B9170, arg, 0x3Cu, 0u, 0u);
    }

    outer = 0;
    do {
        uint32_t side;
        if (outer == 0) {
            side = FIELD(uint8_t, param_1, 2) & 1u;
        } else {
            side = 1u - (FIELD(uint8_t, param_1, 2) & 1u);
        }
        int32_t i = 10;
        int32_t *elem = &tmp[side * 11u + 10u];
        do {
            if (*elem != 0) {
                CALL_CDECL(0x00575160, side, (uint32_t)i, 0u);
            }
            i--;
            elem--;
        } while (i > -1);
        outer++;
    } while (outer < 2u);

    return 0u;
}
