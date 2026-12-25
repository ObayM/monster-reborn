#include "../decomp.h"

/* handles a status/update request and may invoke board-state callbacks */
GAME_FN(0x58cca0, CDECLCALL, uint16_t, sub_58cca0, (uint8_t *obj)) {
    uint16_t w = FIELD(uint16_t, obj, 0x04);

    if ((w & 4) != 0) {
        FIELD(uint16_t, obj, 0x04) = (uint16_t)(w | 8);
        return 0;
    }

    uint32_t mode = GAME_VAR(uint8_t, Ask_RunStep);
    if (mode != 0x7f) {
        if (mode != 0x80) {
            return 0;
        }

        if (FIELD(uint16_t, obj, 0x0a) != 2) {
            uint32_t b1 = FIELD(uint8_t, obj, 0x10);
            uint32_t b2 = FIELD(uint8_t, obj, 0x11);
            uint32_t idx = b2 * 0x90u + (b1 & 1u) * 0xd44u;

            if (((FIELD(uint32_t, (uint8_t *)Place_Card, idx) & 0xfffu) != 0) &&
                ((FIELD(uint8_t, (uint8_t *)Place_Flags, idx) & 1u) == 0) &&
                ((uint32_t)(FIELD(uint8_t, obj, 0x02) & 1u) != b1)) {
                CALL(Effect_SwitchPosition, (uint32_t)(uintptr_t)obj, b1, b2, 0u, 0u);
            }
        }
        return 0x7f;
    }

    if (FIELD(uint16_t, obj, 0x0a) == 1) {
        FIELD(uint16_t, obj, 0x04) = (uint16_t)(w | 8);
        return 0;
    }

    uint32_t v = CALL(Effect_GetTarget, (uint32_t)(uintptr_t)obj, 0u);
    uint32_t lo = v & 0xffu;
    uint32_t hi = (v >> 8) & 0xffu;
    uint32_t idx = hi * 0x90u + (lo & 1u) * 0xd44u;

    if (((FIELD(uint32_t, (uint8_t *)Place_Card, idx) & 0xfffu) != 0) &&
        ((FIELD(uint8_t, (uint8_t *)Place_Flags, idx) & 2u) != 0)) {
        uint32_t f2 = FIELD(uint8_t, obj, 0x02);
        if ((f2 & 1u) == lo) {
            uint32_t arg2 = (((f2 >> 1) & 0x1fu) << 8) | (f2 & 1u);
            CALL(Place_LinkEquip, f2 & 1u, arg2, v);
            return 0;
        }
    }

    FIELD(uint8_t, obj, 0x04) =
        (uint8_t)(FIELD(uint8_t, obj, 0x04) | 8u);
    return 0;
}
