#include "../decomp.h"

#define ST32 GAME_VAR(uint32_t, 0xa55ce8)
#define ST16 GAME_VAR(uint16_t, 0xa55ce8)

/* state machine step driven by the bit field at 0xa55ce8 */
GAME_FN(0x597e90, CDECLCALL, uint32_t, StateMachine_Step_597e90, (void)) {
    uint32_t v, r, t;

    v = (ST32 >> 5) & 0x3f;
    switch (v) {
    case 0:
        if (CALL_CDECL(0x5bc050) != 0) return 1;
        ST16 &= 0xbfff;
        CALL_CDECL(0x5bddf0, 0xa55d00, 0x14);
        t = GAME_VAR(uint16_t, 0xa55d02) & 0xfffe;
        GAME_VAR(uint16_t, 0xa55d02) =
            (uint16_t)(((ST32 >> 0xb) & 1) | t);
        r = CALL_CDECL(0x597a00, (ST32 >> 0xb) & 1);
        if (r == 0) goto set640;
        t = ST32;
        ST16 ^= (uint16_t)((((t & 0xffe0) + 0x20) ^ t) & 0x7e0);
        goto case1;

    case 1:
    case1: {
        uint32_t edx = ST32;
        uint32_t esi = (edx >> 0xb) & 1;
        uint32_t a54e5c = GAME_VAR(uint32_t, 0xa54e5c);
        uint32_t bx = ((a54e5c & 0xff) >> 1) & 3;

        if (((bx >> (esi & 31)) & 1) != 0) {
            r = CALL_CDECL(0x5b3b50, (ST32 >> 0xb) & 1);
            if (r != 0) {
                ST16 = (uint16_t)((ST32 & 0xf97f) | 0x160);
                return 0;
            }
            ST16 = (uint16_t)((ST32 & 0xfe5f) | 0x640);
            return 0;
        }
        if ((GAME_VAR(uint8_t, 0xa577fa) & 0x10) != 0 &&
            (uint16_t)esi == (uint16_t)((~a54e5c) & 1)) {
            ST16 = (uint16_t)((edx & 0xfa9f) | 0x280);
            return 0;
        }
        {
            uint8_t *buf = (uint8_t *)guest_frame() + 0x64;
            CALL_CDECL(0x597b50, (uint32_t)(uintptr_t)buf);
            CALL_CDECL(0x5bf800, (uint32_t)(uintptr_t)buf);
        }
        CALL_CDECL(0x5bf9a0, 1, 0);
        t = ST32;
        ST16 ^= (uint16_t)((((t & 0xffe0) + 0x20) ^ t) & 0x7e0);
        return 0;
    }

    case 2:
        if (GAME_VAR(uint16_t, 0xa558b4) == 0) goto set640;
        GAME_VAR(uint16_t, 0xa57804) &= 0xfffc;
        ST16 = (uint16_t)((ST32 & 0xf95f) | 0x140);
        return 0;

    case 10:
        r = CALL_CDECL(0x5beed0);
        if (r == 0 || (GAME_VAR(uint8_t, 0xa54e54) & 2) != 0) {
            GAME_VAR(uint16_t, 0xa57804) &= 0xfffe;
            GAME_VAR(uint16_t, 0xa57808) &= 0xff00;
            CALL_CDECL(0x5bf4b0);
            if ((GAME_VAR(uint32_t, 0xa54e54) & 0x102) == 0) return 0;
            ST16 = (uint16_t)((ST32 & 0xf83f) | 0x20);
            return 0;
        }
        r = CALL_CDECL(0x5b88d0);
        if (r != 0 || (GAME_VAR(uint8_t, 0xa57804) & 1) == 0) {
            uint32_t esi = GAME_VAR(uint32_t, 0xa55048);
            uint32_t edi = GAME_VAR(uint32_t, 0xa55044);
            uint32_t ebp = GAME_VAR(uint32_t, 0xa5504c);
            int body = 0;

            switch (esi) {
            case 0: case 5: case 10: case 0xb:
                if ((uint16_t)CALL_CDECL(0x5beeb0) != 0 &&
                    CALL_CDECL(0x5beed0) != 0)
                    body = 1;
                break;
            case 0xc: case 0xd: case 0xe: case 0xf:
                body = 1;
                break;
            default:
                break;
            }
            if (body) {
                uint16_t ax;
                GAME_VAR(uint16_t, 0xa57808) &= 0xff00;
                ax = (uint16_t)CALL_CDECL(0x5975c0, 0xa55d00, edi, esi, ebp);
                GAME_VAR(uint16_t, 0xa57806) = ax;
                t = (((ax != 0) ? 1u : 0u) ^
                     (uint32_t)GAME_VAR(uint8_t, 0xa57804)) & 1u;
                GAME_VAR(uint16_t, 0xa57804) ^= (uint16_t)t;
            }
            CALL_CDECL(0x5b88a0);
            if ((GAME_VAR(uint8_t, 0xa57804) & 1) == 0) {
                GAME_VAR(uint16_t, 0xa57808) &= 0xff00;
                CALL_CDECL(0x5bf4b0);
            } else {
                CALL_CDECL(0x5b8910);
            }
        } else {
            CALL_CDECL(0x5b8910);
        }
        if ((GAME_VAR(uint8_t, 0xa57804) & 2) == 0) return 0;
        t = ST32;
        ST16 ^= (uint16_t)((((t & 0xffe0) + 0x20) ^ t) & 0x7e0);
        return 0;

    case 0xb: {
        uint32_t bp, edi;
        if ((GAME_VAR(uint8_t, 0xa57804) & 0x78) == 0x60) {
            uint32_t ax = GAME_VAR(uint16_t, 0xa5780a);
            CALL_CDECL(0x41cea0, (ax >> 8) & 1, ax >> 9);
            ax = GAME_VAR(uint16_t, 0xa5780a);
            CALL_CDECL(0x40c940, (ax >> 8) & 1, (ax >> 9) - 0xb,
                       0xffffffff, ax >> 9);
            GAME_VAR(uint16_t, 0xa57804) &= 0xfffd;
            t = ST32;
            ST16 ^= (uint16_t)(((((t & 0xffe0) - 1) ^ t)) & 0x7e0);
            return 0;
        }
        bp = GAME_VAR(uint16_t, 0xa5780a);
        edi = bp >> 9;
        if (edi == 0 || edi == 5) {
            uint32_t edx = GAME_VAR(uint32_t, 0xa5780c);
            uint32_t side, idx, flag, a1, a2, tv;
            GAME_VAR(uint16_t, 0xa57804) &= 0xfffd;
            side = (bp >> 8) & 1;
            idx = (edx & 0xff) + edi;
            flag = (GAME_VAR(uint8_t,
                             0xa55d7a + idx * 0x90 + side * 0xd44) & 2) != 0;
            if (!flag) {
                CALL_CDECL(0x5b9170, ((bp & 0xff01) << 7) | 0x91,
                           (edx & 0xff) + (bp >> 9), 0, 0);
                edx = GAME_VAR(uint32_t, 0xa5780c);
                bp = GAME_VAR(uint16_t, 0xa5780a);
            }
            idx = (edx & 0xff) + (bp >> 9);
            side = (bp >> 8) & 1;
            a1 = (((((bp & 0xff00) << 2) | (flag ? 1u : 0u)) << 0x15) |
                  ((idx << 16) & 0x1f0000) |
                  (uint32_t)GAME_VAR(uint16_t, 0xa57802));
            tv = GAME_VAR(uint32_t,
                          0xa55d74 + idx * 0x90 + side * 0xd44);
            a2 = ((tv >> 0xc) & 1) + ((tv >> 0x18) & 0x7f) * 2;
            CALL_CDECL(0x5ba4d0, a1, a2, 0);
        } else if (edi == 0xb) {
            CALL_CDECL(0x59fd60, 1, 0, 0xa55d00);
            if ((GAME_VAR(uint8_t, 0xa57804) & 2) != 0) return 0;
        } else if (edi == 0xd || edi == 0xe) {
            CALL_CDECL(0x59ff50, 0, (bp >> 8) & 1, edi);
        }
        ST16 = (uint16_t)((ST32 & 0xdfff) | 0x4000);
        return 1;
    }

    case 0x14: {
        uint8_t *buf = (uint8_t *)guest_frame() + 0x10;
        uint32_t n = (GAME_VAR(uint32_t, 0xa55c94) >> 8) & 0x7f;
        uint32_t pos = 1;
        uint32_t i = 0;

        buf[0] = (uint8_t)(GAME_VAR(uint8_t, 0xa55c95) & 0x7f);
        if ((int32_t)n > 0) {
            do {
                uint32_t dw;
                buf[pos] = GAME_VAR(uint8_t, 0xa55c96 + i);
                dw = GAME_VAR(uint32_t, 0xa55ca8 + i * 4);
                pos++;
                *(uint32_t *)(buf + pos) = dw;
                pos += 4;
                i++;
            } while ((int32_t)i < (int32_t)n);
        }
        CALL_CDECL(0x5bd090, 0xf059, (uint32_t)(uintptr_t)buf, pos);
        CALL_CDECL(0x5bd090, 0xf051, 0, 0);
        ST16 &= 0xbfff;
        t = ST32;
        GAME_VAR(uint32_t, 0xa58260) &= 0xfffffbff;
        {
            uint32_t ecx = ((t & 0xffe0) + 0x20) ^ t;
            ST16 ^= (uint16_t)(ecx & 0x7e0);
        }
        return 0;
    }

    case 0x15:
        if ((GAME_VAR(uint32_t, 0xa58260) & 0x400) == 0) return 0;
        if ((ST32 & 0x4000) != 0) goto ret1_dfff;
        goto set640;

    case 0x32: {
        uint32_t e, d;
        e = ((ST32 >> 0xb) & 1) + 1;
        t = ((e * 31) << 0xb) ^ ST32;
        ST16 ^= (uint16_t)(t & 0x800);
        d = ST32;
        if ((((d >> 1) & 0x800) ^ (d & 0x800)) != 0) {
            ST16 &= 0xf81f;
            return 0;
        }
        GAME_VAR(uint16_t, 0xa55c94) &= 0x80ff;
        goto ret1_dfff;
    }

    default:
        return 1;
    }

set640:
    ST16 = (uint16_t)((ST32 & 0xfe5f) | 0x640);
    return 0;

ret1_dfff:
    ST16 &= 0xdfff;
    return 1;
}
