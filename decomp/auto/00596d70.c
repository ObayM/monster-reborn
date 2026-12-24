#include "../decomp.h"

/* dispatches on a global state byte and advances a small state machine */
GAME_FN(0x596d70, CDECLCALL, uint32_t, sub_596d70, (uint8_t *param_1)) {
    uint8_t buf[256];
    uint32_t state = GAME_VAR(uint8_t, 0x00A55C8E);

    switch (state) {
    case 0: {
        FIELD(uint16_t, param_1, 4) &= 0x1fff;
        uint32_t sel = FIELD(uint8_t, param_1, 2) & 1u;
        uint32_t flags = GAME_VAR(uint32_t, 0x00A54E5C);
        if (((((flags >> 1) & 3u) >> sel) & 1u) == 0u) {
            CALL_CDECL(0x005BDFC0, (uint32_t)buf, 0x9Bu, 2u);
            CALL_CDECL(0x005BF800, (uint32_t)buf);
            uint8_t cur = GAME_VAR(uint8_t, 0x00A55C8E);
            GAME_VAR(uint8_t, 0x00A55C8E) = (uint8_t)(cur + 1u);
            return 0;
        }

        int32_t found = 0;
        int32_t outer = 0;
        do {
            int32_t inner = 0;
            uint32_t b = (FIELD(uint8_t, param_1, 2) & 1u) ^ (outer == 0 ? 1u : 0u);
            do {
                uint32_t r = CALL_CDECL(0x00569F70, b, (uint32_t)inner);
                if (r != 0u) {
                    uint32_t low = (((uint32_t)FIELD(uint16_t, param_1, 2) << 15) & 0xffffu) | 8u;
                    uint32_t third = ((uint32_t)(uint8_t)inner) << 8;
                    CALL_CDECL(0x005B9170, (r & 0xffff0000u) | low, b, third, 1u);
                    CALL_CDECL(0x00592A50, (uint32_t)param_1, third | b);
                    found = found + 1;
                    if (found > 1) {
                        return 1;
                    }
                }
                inner = inner + 1;
            } while (inner < 5);
            outer = outer + 1;
        } while (outer < 2);
        return 1;
    }

    case 1: {
        if ((GAME_VAR(uint32_t, 0x00A54E54) & 0x102u) != 0u) {
            uint8_t cur = GAME_VAR(uint8_t, 0x00A55C8E);
            GAME_VAR(uint8_t, 0x00A55C8E) = (uint8_t)(cur - 1u);
            return 0;
        }

        CALL_CDECL(0x005929D0);
        uint32_t side = GAME_VAR(uint32_t, 0x00A55044);
        uint32_t sum = GAME_VAR(uint32_t, 0x00A55048) + GAME_VAR(uint32_t, 0x00A5504C);
        int32_t idx = (int32_t)sum;
        if (4 < idx) {
            return 0;
        }
        uint32_t r = CALL_CDECL(0x00569F70, GAME_VAR(uint32_t, 0x00A55044), (uint32_t)idx);
        if (r == 0u) {
            return 0;
        }

        CALL_CDECL(0x00449780, side, (uint32_t)idx);
        if ((GAME_VAR(uint32_t, 0x00A54E54) & 0x201u) == 0u) {
            return 0;
        }

        uint32_t low = (((uint32_t)FIELD(uint16_t, param_1, 2) << 15) & 0xffffu) | 8u;
        uint32_t first = (GAME_VAR(uint32_t, 0x00A54E54) & 0xffff0000u) | low;
        uint32_t third = ((uint32_t)(uint8_t)idx) << 8;
        CALL_CDECL(0x005B9170, first, side, third, 1u);
        uint32_t packed = third | (side & 0xffu);
        CALL_CDECL(0x00592A50, (uint32_t)param_1, packed);

        uint8_t cur = GAME_VAR(uint8_t, 0x00A55C8E);
        GAME_VAR(uint8_t, 0x00A55C8E) = (uint8_t)(cur + 1u);
        return 0;
    }

    case 2: {
        uint8_t cur = GAME_VAR(uint8_t, 0x00A55C8E);
        GAME_VAR(uint8_t, 0x00A55C8E) = (uint8_t)(cur + 1u);
        return 0;
    }

    case 3: {
        if ((GAME_VAR(uint32_t, 0x00A54E54) & 0x102u) != 0u) {
            return 0;
        }

        CALL_CDECL(0x005929D0);
        uint32_t side = GAME_VAR(uint32_t, 0x00A55044);
        uint32_t sum = GAME_VAR(uint32_t, 0x00A55048) + GAME_VAR(uint32_t, 0x00A5504C);
        int32_t idx = (int32_t)sum;
        if (4 < idx) {
            return 0;
        }
        uint32_t r = CALL_CDECL(0x00569F70, GAME_VAR(uint32_t, 0x00A55044), (uint32_t)idx);
        if (r == 0u) {
            return 0;
        }

        uint32_t third = ((uint32_t)(uint8_t)idx) << 8;
        uint32_t packed = third | (side & 0xffu);
        if ((uint16_t)packed == FIELD(uint16_t, param_1, 6)) {
            return 0;
        }

        CALL_CDECL(0x00449780, side, (uint32_t)idx);
        if ((GAME_VAR(uint32_t, 0x00A54E54) & 0x201u) == 0u) {
            return 0;
        }

        uint32_t low = (((uint32_t)FIELD(uint16_t, param_1, 2) << 15) & 0xffffu) | 8u;
        CALL_CDECL(0x005B9170, low, side, third, 1u);
        CALL_CDECL(0x00592A50, (uint32_t)param_1, packed);

        uint8_t cur = GAME_VAR(uint8_t, 0x00A55C8E);
        GAME_VAR(uint8_t, 0x00A55C8E) = (uint8_t)(cur + 1u);
        return 0;
    }

    default:
        return 1;
    }
}
