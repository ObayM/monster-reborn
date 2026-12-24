#include "../decomp.h"

/* Handles a card slot event based on its flags and the current global mode. */
GAME_FN(0x5901a0, CDECLCALL, uint16_t, sub_5901a0_5901a0, (uint8_t *param)) {
    uint16_t w1 = FIELD(uint16_t, param, 2);
    if ((w1 & 0x3000) != 0x2000) {
        uint16_t w0 = FIELD(uint16_t, param, 0);
        uint32_t esi = (((uint32_t)w1 >> 14) & 1u) ^ ((uint32_t)w1 & 1u);
        CALL_CDECL(0x579790, esi, (uint32_t)w0, 3);
        uint32_t b = ((uint32_t)GAME_VAR(uint8_t, 0xa54e5c) >> 1) & 3u;
        uint16_t ax = (uint16_t)b;
        ax = (uint16_t)((uint32_t)ax >> (esi & 31u));
        if (((uint8_t)~ax & 1u) != 0) {
            CALL_CDECL(0x5bf800, 0x9c);
        }
        return 0;
    }

    uint8_t mode = GAME_VAR(uint8_t, 0xa55c8a);
    if (mode == 0x7e) {
        uint32_t id = CALL_CDECL(0x4022e0, (uint32_t)FIELD(uint16_t, param, 0)) & 0xffffu;
        uint32_t diff = id - 0x596u;
        if (diff > 0xeu) return 0;
        switch (id) {
        case 0x596: {
            uint32_t v1 = FIELD(uint32_t, (uint8_t *)CALL_CDECL(0x40cab0), 0);
            uint32_t v2 = FIELD(uint32_t, (uint8_t *)CALL_CDECL(0x40cab0), 0);
            uint32_t val = ((v2 >> 12) & 1u) + ((v1 >> 24) & 0x7fu) * 2u;
            uint32_t flag = (uint32_t)(FIELD(uint16_t, param, 2) & 1u);
            CALL_CDECL(0x575900, flag, val, 1);
            return 0;
        }
        case 0x599:
        case 0x59f: {
            uint32_t v1 = FIELD(uint32_t, (uint8_t *)CALL_CDECL(0x40cab0), 0);
            uint32_t v2 = FIELD(uint32_t, (uint8_t *)CALL_CDECL(0x40cab0), 0);
            uint32_t val = ((v2 >> 12) & 1u) + ((v1 >> 24) & 0x7fu) * 2u;
            uint32_t flag = (uint32_t)(FIELD(uint16_t, param, 2) & 1u);
            CALL_CDECL(0x575900, flag, val, 0);
            return 0;
        }
        case 0x5a4: {
            uint32_t u = CALL_CDECL(0x40cab0);
            uint32_t flag = (uint32_t)(FIELD(uint16_t, param, 2) & 1u);
            CALL_CDECL(0x575d50, (uint32_t)param, flag, u);
            return 0;
        }
        default:
            return 0;
        }
    }
    if (mode == 0x7f) {
        uint32_t id = CALL_CDECL(0x4022e0, (uint32_t)FIELD(uint16_t, param, 0)) & 0xffffu;
        uint32_t flag = (uint32_t)(FIELD(uint16_t, param, 2) & 1u);
        CALL_CDECL(0x40c940, flag, 6, id, 0);
        return 0x7e;
    }
    if (mode == 0x80) {
        uint32_t cid = CALL_CDECL(0x4022e0, (uint32_t)FIELD(uint16_t, param, 0));
        uint32_t flag = (uint32_t)(FIELD(uint16_t, param, 2) & 1u);
        uint32_t built = CALL_CDECL(0x599e30, flag, cid, 0);
        if (built == 0) return 0;
        uint16_t w1b = FIELD(uint16_t, param, 2);
        uint16_t dx = (uint16_t)(((uint32_t)GAME_VAR(uint8_t, 0xa54e5c) >> 1) & 3u);
        dx = (uint16_t)((uint32_t)dx >> ((uint32_t)w1b & 1u));
        if ((dx & 1u) != 0) {
            uint32_t flag2 = (uint32_t)(w1b & 1u);
            CALL_CDECL(0x5af5a0, flag2, (uint32_t)FIELD(uint16_t, param, 0), 0);
            return 0x7e;
        }
        uint32_t id = CALL_CDECL(0x4022e0, (uint32_t)FIELD(uint16_t, param, 0)) & 0xffffu;
        uint32_t diff = id - 0x596u;
        if (diff > 0xeu) return 0x7f;
        switch (id) {
        case 0x596:
        case 0x599:
            CALL_CDECL(0x5bf800, 0x4c);
            return 0x7f;
        case 0x59f:
            CALL_CDECL(0x5bf800, 0x4e);
            return 0x7f;
        case 0x5a4:
            CALL_CDECL(0x5bf800, 0x4d);
            return 0x7f;
        default:
            return 0x7f;
        }
    }
    return 0;
}
