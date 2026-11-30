#include "../decomp.h"

/* checks both players' monster zones for card 0x464 and, if it fires, builds a bitmask of other targets and notifies */
GAME_FN(0x59d090, CDECLCALL, uint32_t, sub_59d090, (void)) {
    uint32_t n;
    for (n = 0; n < 2; n++) {
        uint32_t player = (GAME_VAR(uint8_t, 0xa577fa) & 1) ^ n;
        uint32_t base = 0xa55d74 + (player & 1) * 0xd44;
        int32_t slot;
        for (slot = 0; slot < 5; slot++) {
            uint32_t v = GAME_VAR(uint32_t, base + slot * 0x90);
            uint32_t id = v & 0xfff;
            if ((uint16_t)CALL_CDECL(0x4022e0, id) == 0x464 &&
                (GAME_VAR(uint8_t, base + slot * 0x90 + 6) & 2) != 0 &&
                CALL_CDECL(0x56b440, id, ((v >> 12) & 1) + ((v >> 24) & 0x7f) * 2) == 0) {
                uint32_t mask = 0;
                uint32_t c;
                int32_t shift = 0;
                for (c = 0; shift < 0x20; c++, shift += 0x10) {
                    uint32_t b2 = 0xa55d7a + (c & 1) * 0xd44;
                    int32_t iv;
                    for (iv = 0; iv < 5; iv++, b2 += 0x90) {
                        if ((GAME_VAR(uint32_t, b2 - 6) & 0xfff) != 0 &&
                            (GAME_VAR(uint8_t, b2) & 2) != 0 &&
                            CALL_CDECL(0x56d790, c, iv, 0x464) == 0) {
                            if (CALL_CDECL(0x56aa70, c, iv) != 0) {
                                mask |= 1u << ((shift + iv) & 31);
                            } else {
                                uint32_t a1 = (((uint32_t)slot & 0xff) << 8) | (player & 0xff);
                                uint32_t a2 = (((uint32_t)iv & 0xff) << 8) | (c & 0xff);
                                CALL_CDECL(0x5747e0, player, a1, a2, 8);
                            }
                        }
                    }
                }
                if (mask == 0) return 0;
                {
                    uint32_t r = CALL_CDECL(0x5699a0, GAME_VAR(uint8_t, 0xa577fa) & 1, 0x464);
                    uint32_t b = GAME_VAR(uint8_t, 0xa577fa) & 1;
                    uint32_t arg;
                    CALL_CDECL(0x5b9170, 0x1e, 0x464, 1, 0);
                    arg = CALL_CDECL(0x402460, 0x464) & 0xffff;
                    CALL_CDECL(0x5777f0, (uint32_t)(r == 0) ^ b, arg, mask);
                }
                return 1;
            }
        }
    }
    return 0;
}
