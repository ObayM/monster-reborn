#include "../decomp.h"

/* checks whether a card can be played/summoned (cost and limit checks), then calls the action routine at 0x59dd90 */
GAME_FN(0x57eac0, CDECLCALL, uint32_t, Card_TryPlay_57eac0, (uint16_t *p2, uint16_t *p3)) {
    uint32_t v = p2[1];
    uint32_t side = ((v >> 14) & 1) ^ (v & 1);
    uint32_t flag = (((v & 0xff) & 0x3e) == 0x16) ? 1 : 0;
    uint32_t id = CALL_CDECL(0x4022e0, (uint32_t)p2[0]) & 0xffff;
    if (id != 0x51 && id != 0x186) {
        if (CALL_CDECL(0x56b440, (uint32_t)p2[0], (uint32_t)((p2[2] >> 5) & 0xff)) != 0) {
            if (side == (GAME_VAR(uint32_t, 0xa54e5c) & 1)) {
                CALL_CDECL(0x45e240, 0x10);
            }
            return 0;
        }
    }
    {
        uint32_t r = CALL_CDECL(0x4025d0, (uint32_t)p2[0]) & 0xffff;
        int blocked = 0;
        if (r == 0x15 && CALL_CDECL(0x5699c0, 0x2ef) != 0) {
            blocked = 1;
        } else if (CALL_CDECL(0x567620, (uint32_t)p2[0], 0xffffffffu) != 0 &&
                   CALL_CDECL(0x5699c0, 0x5fa) != 0) {
            blocked = 1;
        }
        if (blocked) {
            if (side == (GAME_VAR(uint32_t, 0xa54e5c) & 1)) {
                CALL_CDECL(0x45e240, 0x14);
            }
            return 0;
        }
    }
    if (p3) {
        int32_t a = (int32_t)CALL_CDECL(0x57e0c0, (uint32_t)p2[0]);
        int32_t b = (int32_t)CALL_CDECL(0x57e0c0, (uint32_t)p3[0]);
        if (a < b) return 0;
    }
    {
        int32_t cost = (int32_t)CALL_CDECL(0x57c450, side, (uint32_t)p2[0]);
        if (flag) {
            int32_t m = (int32_t)CALL_CDECL(0x5699c0, 0x436);
            cost = cost + m * 500;
        }
        {
            uint32_t lim = GAME_VAR(uint16_t, 0xa55d64 + (side & 1) * 0xd44);
            if ((int32_t)lim <= cost) {
                if (side == (GAME_VAR(uint32_t, 0xa54e5c) & 1)) {
                    CALL_CDECL(0x45e240, 0x17);
                }
                return 0;
            }
        }
    }
    return CALL_CDECL(0x59dd90, p2, p3, flag);
}
