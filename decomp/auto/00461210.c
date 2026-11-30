#include "../decomp.h"

/* handles a game message (0xfc64-0xfc67): updates state locally, or sends it over the network when 0x44b980 returns nonzero */
GAME_FN(0x461210, THISCALL, void, sub_461210, (uint32_t self, int32_t msg)) {
    uint16_t buf[2];
    int32_t r;
    int32_t t;
    uint32_t u;

    if (CALL_CDECL(0x44b980) == 0) {
        if (msg == 0xfc64) {
            FIELD(uint32_t, self, 0xa4) = 1;
            return;
        }
        if (msg == 0xfc65) {
            u = CALL_THIS(0x55c140, 0x5f25e8) % 3u;
            t = FIELD(int32_t, self, 0xc4);
            FIELD(uint32_t, self, 0xcc) = u;
            if ((int32_t)u > t) {
                r = (int32_t)u - t;
            } else {
                r = 3 - ((t - (int32_t)u) % 3);
            }
            if (FIELD(int32_t, self, 0xd4) != 0 && (r % 3) == 0) {
                u = CALL_THIS(0x55c140, 0x5f25e8) % 3u;
                FIELD(uint32_t, self, 0xcc) = u;
            }
            FIELD(int32_t, self, 0xd4) = FIELD(int32_t, self, 0xd4) + 1;
            u = CALL_THIS(0x55c140, 0x5f25e8);
            FIELD(uint32_t, self, 0xd8) = u & 1;
            return;
        }
        if (msg == 0xfc67) {
            FIELD(uint32_t, self, 0xa4) = 7;
            return;
        }
        return;
    }

    buf[0] = (uint16_t)msg;
    switch ((uint32_t)(msg - 0xfc64)) {
    case 0:
    case 3:
        CALL_CDECL(0x443e40, (uint32_t)buf, 2);
        break;
    case 1:
        buf[1] = (uint16_t)(FIELD(int32_t, self, 0xc4) % 3);
        CALL_CDECL(0x443e40, (uint32_t)buf, 4);
        break;
    case 2:
        buf[1] = FIELD(uint16_t, self, 0xd8);
        CALL_CDECL(0x443e40, (uint32_t)buf, 4);
        break;
    default:
        break;
    }
}
