#include "../decomp.h"

/* advances a small state machine and posts one of several events depending on its state */
GAME_FN(0x5acf10, THISCALL, uint32_t, StateMachine_Step_5acf10, (uint32_t self))
{
    uint16_t w = GAME_VAR(uint16_t, 0xa5508e);
    uint32_t idx = ((uint32_t)w >> 5) & 0x7fu;

    if (idx > 4u)
        return 1u;

    switch (idx) {
    case 0:
        w = (uint16_t)((w & 0xf05fu) | 0x40u);
        GAME_VAR(uint16_t, 0xa5508e) = w;
        /* fall through */
    case 2: {
        uint32_t d80 = GAME_VAR(uint32_t, 0xa55080);
        if (d80 & 0x4000u) {
            uint32_t arg = (d80 & 0xffff0000u) | (uint32_t)GAME_VAR(uint16_t, 0xa55084);
            uint32_t r = CALL_CDECL(0x4022e0, arg);
            d80 = GAME_VAR(uint32_t, 0xa55080);
            CALL_CDECL(0x5b9170, (d80 << 15) | 0xe6u, r, 0u, 4u);
        }
        break;
    }
    case 3: {
        uint32_t r1 = CALL_CDECL(0x4022e0, (uint32_t)GAME_VAR(uint16_t, 0xa55084));
        if ((r1 & 0xffffu) >= 0x780u) {
            uint32_t r2 = CALL_CDECL(0x4022e0, (uint32_t)GAME_VAR(uint16_t, 0xa55084));
            if ((r2 & 0xffffu) <= 0x783u) {
                uint32_t d80 = GAME_VAR(uint32_t, 0xa55080);
                uint32_t d88 = GAME_VAR(uint32_t, 0xa55088);
                uint32_t cl = ((d80 >> 14) & 1u) | (((d80 >> 15) & 1u) << 1)
                            | (((d80 >> 1) & 0x0fu) << 4);
                CALL_CDECL(0x5b9170, (d80 << 15) | 0xa5u, cl << 8,
                           (r2 & 0xffff0000u) | (d88 & 0xffffu), d88 >> 16);
                break;
            }
        }
        {
            uint32_t d80 = GAME_VAR(uint32_t, 0xa55080);
            uint32_t d88 = GAME_VAR(uint32_t, 0xa55088);
            uint32_t arg2 = (((d80 >> 1) & 0x1fu) << 8) | (d80 & 1u);
            uint32_t arg3 = (((d88 >> 24) & 0x7fu) * 2u) + ((d88 >> 12) & 1u);
            uint32_t arg4 = (((d80 >> 15) & 1u) << 8) | ((d80 >> 14) & 1u);
            CALL_CDECL(0x5b9170, 0x70u, arg2, arg3, arg4);
        }
        break;
    }
    case 4: {
        uint32_t d80 = GAME_VAR(uint32_t, 0xa55080);
        uint32_t n = (d80 >> 1) & 0x1fu;
        uint32_t a = d80 & 1u;
        uint32_t v = *(const uint32_t *)(0xa55d74u + n * 0x90u + a * 0xd44u);
        if ((v & 0xfffu) == 0u)
            return 1u;
        CALL_CDECL(0x5b9170, (d80 << 15) | 0x92u, n,
                   (v & 0xffff0000u) | (uint32_t)GAME_VAR(uint16_t, 0xa5508c), 0u);
        d80 = GAME_VAR(uint32_t, 0xa55080);
        if (d80 & 0x4000u) {
            uint32_t cl = (((d80 >> 15) & 1u) << 5) | (((d80 >> 1) & 0x0fu) << 1) | (d80 & 1u);
            uint32_t local16 = ((cl << 8) | (self & 0xc0ffu)) & 0xffffu;
            uint32_t n2 = (d80 >> 1) & 0x1fu;
            uint32_t a2 = d80 & 1u;
            uint32_t v2 = *(const uint32_t *)(0xa55d74u + n2 * 0x90u + a2 * 0xd44u);
            uint32_t av = ((((v2 >> 24) & 0x7fu) * 2u) + ((v2 >> 12) & 1u)) & 0xffu;
            local16 = (local16 & 0xff00u) | av;
            {
                uint32_t w84 = (uint32_t)GAME_VAR(uint16_t, 0xa55084);
                uint32_t r3 = CALL_CDECL(0x4022e0, w84) & 0xffffu;
                if (r3 == 0x4deu || r3 == 0x5f6u) {
                    uint32_t d80b = GAME_VAR(uint32_t, 0xa55080);
                    uint32_t w84b = (uint32_t)GAME_VAR(uint16_t, 0xa55084);
                    uint32_t arg1 = ((((d80b & 0x3eu) | (d80b << 16) | 0x1c40u) << 15) | w84b);
                    CALL_CDECL(0x5ba490, arg1, local16 & 0xffu, local16);
                }
            }
        }
        break;
    }
    default:
        return 1u;
    }

    {
        uint16_t cur = GAME_VAR(uint16_t, 0xa5508e);
        uint32_t t = ((((uint32_t)cur & 0xffe0u) + 0x20u) ^ (uint32_t)cur) & 0xfe0u;
        GAME_VAR(uint16_t, 0xa5508e) = (uint16_t)(cur ^ (uint16_t)t);
    }
    return 0u;
}
