#include "../decomp.h"

/* validates a card/side pair and posts card and aura events for the slots involved; returns 0 */
GAME_FN(0x584a90, CDECLCALL, uint32_t, sub_584a90, (uint16_t *param)) {
    const uint8_t *base = (const uint8_t *)0xa55d74;
    uint32_t w0 = *(const uint16_t *)param;
    uint32_t w1 = *(const uint16_t *)((const uint8_t *)param + 2);
    uint32_t side = w1 & 1u;
    uint32_t other_side = 1u - side;
    uint32_t idx = (w1 >> 1) & 0x1fu;

    uint32_t card_val = *(const uint32_t *)(base + side * 3396u + idx * 144u) & 0xfffu;
    uint32_t other_base = other_side * 3396u + 0x5a0u;
    uint32_t other_val = *(const uint32_t *)(base + other_base) & 0xfffu;

    if (card_val != w0) {
        return 0;
    }
    if (other_val != 0 && (base[other_base + 6] & 2) != 0) {
        CALL_CDECL(0x577880, param, other_side, 10);
    }

    for (uint32_t outer = 0; outer < 2; outer++) {
        for (uint32_t inner = 0; inner <= 4; inner++) {
            const uint8_t *slot = base + outer * 3396u + inner * 144u;
            if ((*(const uint32_t *)slot & 0xfffu) != 0 && (slot[6] & 2) != 0) {
                CALL_CDECL(0x5747e0, w1 & 1u,
                           (((w1 >> 1) & 0x1fu) << 8) | (w1 & 1u),
                           (inner << 8) | outer, 8);
            }
        }
    }

    if (w0 != other_val) {
        uint32_t id1 = CALL_CDECL(0x4022e0, w0);
        uint32_t index1 = CALL_CDECL(0x569660, id1);
        uint32_t ev = ((w1 << 15) & 0x8000u) | 0x11u;
        CALL_CDECL(0x5b9170, ev, index1, 1, 0);
        uint32_t id2 = CALL_CDECL(0x4022e0, other_val);
        if ((uint16_t)id2 == 0x14du) {
            uint32_t mask = 0;
            for (uint32_t outer2 = 0; outer2 < 2; outer2++) {
                for (uint32_t i = 5; i <= 10; i++) {
                    const uint8_t *slot = base + outer2 * 3396u + i * 144u;
                    uint32_t id = *(const uint16_t *)slot & 0xfffu;
                    uint32_t r = CALL_CDECL(0x4022e0, id);
                    if ((uint16_t)r == 0x58fu && (slot[6] & 2) != 0 && (slot[0x8c] & 0x20) == 0) {
                        mask |= 1u << ((outer2 * 16u + i) & 31u);
                    }
                }
            }
            CALL_CDECL(0x576940, param, mask);
        }
    }
    return 0;
}
