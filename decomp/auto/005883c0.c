#include "../decomp.h"

/* scans five card slots, selects a special card by signed rank, and posts an event when required */
static uint32_t sub_5883c0_failcode(void) {
    return ((GAME_VAR(uint32_t, 0xa54e54) & 0x102u) != 0u) ? 0x80u : 0x7fu;
}

GAME_FN(0x5883c0, CDECLCALL, uint32_t, sub_5883c0, (uint8_t *card)) {
    int32_t best = -1;
    int32_t count = 0;
    uint32_t bestIdx = 0xffffffffu;
    int32_t i;

    if ((FIELD(uint8_t, card, 4) & 4u) != 0u) {
        return 0;
    }

    for (i = 0; i < 5; i++) {
        uint32_t bit = (uint32_t)(FIELD(uint8_t, card, 2) & 1u);
        uint32_t dir = 1u - bit;

        if (CALL_CDECL(0x59dc50, (uint32_t)card, dir, (uint32_t)i) == 0u) {
            continue;
        }

        {
            int32_t v = (int32_t)CALL_CDECL(0x56f690, dir, (uint32_t)i);

            if (v == best) {
                count++;
            } else {
                uint32_t id =
                    CALL_CDECL(0x4022e0, (uint32_t)FIELD(uint16_t, card, 0)) & 0xffffu;

                if (id == 0x2adu) {
                    if (best < 0 || v > best) {
                        best = v;
                        bestIdx = (uint32_t)i;
                        count = 1;
                    }
                } else if (id == 0x3e9u) {
                    if (best < 0 || v < best) {
                        best = v;
                        bestIdx = (uint32_t)i;
                        count = 1;
                    }
                }
            }
        }
    }

    if (count == 0) {
        return 0;
    }

    if (count > 1) {
        uint32_t g = (uint32_t)GAME_VAR(uint8_t, 0xa55c8a);

        if (g == 0x7fu) {
            CALL_CDECL(0x5929d0);

            if (CALL_CDECL(0x5aa440, 0xe00000u) == 0u) {
                return sub_5883c0_failcode();
            }

            {
                uint32_t a48 = GAME_VAR(uint32_t, 0xa55048);
                uint32_t a4c = GAME_VAR(uint32_t, 0xa5504c);
                uint32_t a44 = GAME_VAR(uint32_t, 0xa55044);
                uint32_t sum = a4c + a48;

                if (CALL_CDECL(0x59dc50, (uint32_t)card, a44, sum) == 0u) {
                    return sub_5883c0_failcode();
                }

                if ((int32_t)CALL_CDECL(0x56f690, a44, sum) != best) {
                    return sub_5883c0_failcode();
                }

                {
                    uint32_t r = CALL_CDECL(0x5aa480);

                    if (r == 0u) {
                        return sub_5883c0_failcode();
                    }

                    {
                        uint32_t b48 = (uint32_t)GAME_VAR(uint8_t, 0xa55048);
                        uint32_t w44 = (uint32_t)GAME_VAR(uint16_t, 0xa55044);
                        uint32_t b4c = (uint32_t)GAME_VAR(uint8_t, 0xa5504c);
                        uint32_t high = r & 0xffff0000u;
                        uint32_t p3 = high | (b4c << 8) | b48;
                        uint32_t p2 = w44;
                        uint32_t p1 =
                            high |
                            ((((uint32_t)FIELD(uint16_t, card, 2)) & 1u) << 15) |
                            8u;

                        CALL_CDECL(0x5b9170, p1, p2, p3, 0u);
                    }

                    bestIdx = sum;
                }
            }
        } else if (g == 0x80u) {
            uint32_t bit = (uint32_t)(FIELD(uint8_t, card, 2) & 1u);
            uint32_t v = (uint32_t)GAME_VAR(uint8_t, 0xa54e5c);

            if (((((v >> 1) & 3u) >> bit) & 1u) == 0u) {
                CALL_CDECL(0x5bf800, 0x62u);
                return 0x7fu;
            }
        }
    }

    {
        uint32_t dir = 1u - (uint32_t)(FIELD(uint8_t, card, 2) & 1u);
        CALL_CDECL(0x577880, (uint32_t)card, dir, bestIdx);
    }

    return 0;
}
