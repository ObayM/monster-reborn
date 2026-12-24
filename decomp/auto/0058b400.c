#include "../decomp.h"

static uint16_t load16(const uint8_t *p) {
    return (uint16_t)((uint16_t)p[0] | ((uint16_t)p[1] << 8));
}

static uint32_t load32(const uint8_t *p) {
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) |
           ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}

static void store32(uint8_t *p, uint32_t v) {
    p[0] = (uint8_t)v;
    p[1] = (uint8_t)(v >> 8);
    p[2] = (uint8_t)(v >> 16);
    p[3] = (uint8_t)(v >> 24);
}

/* state-machine handler for commands 0x64/0x7e/0x7f/0x80 */
GAME_FN(0x58b400, CDECLCALL, uint32_t, sub_58b400, (uint8_t *param_1)) {
    uint8_t *base = param_1;
    uint16_t state = GAME_VAR(uint16_t, 0xa55c8a);
    uint32_t idx = ((uint32_t)state >> 8) ^
                   ((uint32_t)GAME_VAR(uint8_t, 0xa577fa) & 1u);
    uint32_t cmd = (uint32_t)state & 0xffu;

    if ((base[4] & 4u) != 0)
        return 0;

    if (cmd == 0x64u) {
        CALL_CDECL(0x579890);
        return 0;
    }

    if (cmd == 0x7eu) {
        uint16_t v = (uint16_t)((((uint32_t)state & 0xff00u) + 0x100u) ^
                                ((uint32_t)state & 0xffu));
        GAME_VAR(uint16_t, 0xa55c8a) = v;
        return (((v & 0xff00u) < 0x200u) ? 0x7fu : 0x64u);
    }

    if (cmd == 0x7fu) {
        uint8_t *slot = (uint8_t *)guest_frame() + 0xc;
        uint32_t r = CALL_CDECL(0x56a000, idx);

        if (r != 0 &&
            (((uint32_t)GAME_VAR(uint8_t, 0xa55c8c) >> (idx & 0x1fu)) & 1u) != 0 &&
            load16(base + idx * 4u + 6u) != 0) {
            uint32_t off = idx * 4u + 6u;
            store32(slot, load32(base + off));

            r = CALL_CDECL(0x56cb40, idx, slot);
            if (r != 0) {
                int16_t t = (int16_t)CALL_CDECL(0x4022e0, (uint32_t)load16(base));
                if (t == 0x45c) {
                    uint32_t r2 = CALL_CDECL(0x567a00,
                                            load32(slot) & 0xfffu,
                                            0x20u, 0xeu, idx);
                    CALL_CDECL(0x5adb10, idx, slot, (r2 != 0) ? 1u : 0u);
                } else if (t == 0x487) {
                    CALL_CDECL(0x5ada20, idx, slot, 0u, 1u, 0x20u, 0xeu, idx);
                    return 0x7eu;
                }
            }
        }
        return 0x7eu;
    }

    if (cmd == 0x80u) {
        GAME_VAR(uint16_t, 0xa55c8a) = (uint16_t)(state & 0xffu);

        uint8_t b = (uint8_t)CALL_CDECL(0x570b40, 0u);
        uint16_t u = (uint16_t)CALL_CDECL(0x570b40, 1u);

        uint8_t oldbyte = GAME_VAR(uint8_t, 0xa55c8c);
        uint16_t oldlow = GAME_VAR(uint16_t, 0xa55c8c);
        uint16_t oldhigh = GAME_VAR(uint16_t, 0xa55c8e);

        uint16_t low = (uint16_t)(
            ((uint16_t)((uint32_t)b ^ (uint32_t)oldbyte) ^ oldlow) |
            (uint16_t)((u & 0x7fu) << 1)
        );
        GAME_VAR(uint32_t, 0xa55c8c) = ((uint32_t)oldhigh << 16) | (uint32_t)low;

        CALL_CDECL(0x579810);
        return 0x7fu;
    }

    return 0;
}
