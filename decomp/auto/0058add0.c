#include "../decomp.h"

typedef struct Cmd Cmd;
struct Cmd {
    uint16_t w0;    /* 0x00 */
    uint16_t w1;    /* 0x02 */
    uint8_t  flags; /* 0x04 */
};
_Static_assert(offsetof(Cmd, w0) == 0 && offsetof(Cmd, w1) == 2 && offsetof(Cmd, flags) == 4, "Cmd");

/* dispatches script opcodes 0x7c..0x80 */
GAME_FN(0x58add0, CDECLCALL, uint16_t, sub_58add0, (Cmd *cmd)) {
    if ((cmd->flags & 4) != 0) return 0;

    uint32_t op = (uint32_t)GAME_VAR(uint8_t, 0xa55c8a);
    uint32_t idx = op - 0x7cu;
    if (idx > 4) return 0;

    switch (idx) {
    case 0: {
        uint32_t v = (((uint32_t)cmd->w1 & 1u) << 15) | 0x60u;
        CALL_CDECL(0x5b9170, v, 1u, 0u, 0u);
        return 1;
    }
    case 1: {
        uint16_t *p = (uint16_t *)CALL_CDECL(0x40cab0);
        uint32_t uv = (uint32_t)(*p & 0xfffu);
        uv = (uint32_t)(uint16_t)CALL_CDECL(0x4022e0, uv);
        uint32_t cond = CALL_CDECL(0x576050, (uint32_t)(((uint8_t *)cmd)[2] & 1u), uv);
        if (cond != 0) {
            p = (uint16_t *)CALL_CDECL(0x40cab0);
            CALL_CDECL(0x578430, (uint32_t)(((uint8_t *)cmd)[2] & 1u),
                       (uint32_t)(*p & 0xfffu));
            uint32_t tab = ((uint32_t)(((uint8_t *)cmd)[2] & 1u)) * 0xd44u;
            uint32_t b = (uint32_t)(*(uint8_t *)((uint8_t *)0xa55d68 + tab));
            p = (uint16_t *)CALL_CDECL(0x40cab0);
            uint32_t uv2 = (uint32_t)(*p & 0xfffu);
            uv2 = (uint32_t)(uint16_t)CALL_CDECL(0x4022e0, uv2);
            uint32_t v = (((uint32_t)cmd->w1 & 1u) << 15) | 0x1fu;
            CALL_CDECL(0x5b9170, v, uv2, b, 0u);
        }
        return 0x7c;
    }
    case 2: {
        uint32_t a = (uint32_t)cmd->w0;
        uint32_t r = (uint32_t)(uint16_t)CALL_CDECL(0x4022e0, a);
        uint32_t sel = (uint32_t)(((uint8_t *)cmd)[2] & 1u);
        CALL_CDECL(0x40c940, sel, 6u, r, 0u);
        return 0x7d;
    }
    case 3: {
        if (GAME_VAR(uint32_t, 0xa558b4) != 0) {
            CALL_CDECL(0x5bf800, 0x33u);
            return 0x7e;
        }
        return 0;
    }
    case 4: {
        uint32_t a = (uint32_t)cmd->w0;
        uint32_t res = (uint32_t)(uint16_t)CALL_CDECL(0x4022e0, a);
        uint32_t sel = (uint32_t)(((uint8_t *)cmd)[2] & 1u);
        uint32_t cond = CALL_CDECL(0x599e30, sel, res, 0u);
        if (cond != 0) {
            uint32_t sel2 = ((uint32_t)cmd->w1) & 1u;
            uint32_t bits = (GAME_VAR(uint32_t, 0xa54e5c) >> 1) & 3u;
            if (((bits >> (sel2 & 31u)) & 1u) != 0) {
                uint32_t sel3 = (uint32_t)(((uint8_t *)cmd)[2] & 1u);
                CALL_CDECL(0x5af5a0, sel3, (uint32_t)cmd->w0, 0u);
                return 0x7d;
            }
            uint32_t a2 = (uint32_t)cmd->w0;
            uint32_t r2 = (uint32_t)(uint16_t)CALL_CDECL(0x4022e0, a2);
            uint32_t code;
            if (r2 == 0x455u) {
                code = 0x31u;
            } else if (r2 == 0x462u) {
                code = 0x32u;
            } else {
                return 0;
            }
            CALL_CDECL(0x5bf800, code);
            CALL_CDECL(0x5bf9a0, 1u, 0u);
            return 0x7f;
        } else {
            uint32_t sel2 = ((uint32_t)cmd->w1) & 1u;
            uint32_t bits = (GAME_VAR(uint32_t, 0xa54e5c) >> 1) & 3u;
            if (((bits >> (sel2 & 31u)) & 1u) == 0) {
                CALL_CDECL(0x5bf800, 0x15u);
                return 1;
            }
            return 0;
        }
    }
    }
    return 0;
}
