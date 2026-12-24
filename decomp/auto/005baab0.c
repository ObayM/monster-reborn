#include "../decomp.h"

static void StateStep_inc_5baab0(void) {
    uint32_t v = (uint32_t)GAME_VAR(uint16_t, 0xa55ce8);
    uint16_t m = (uint16_t)(((v + 1u) ^ v) & 0x1fu);
    uint16_t s = GAME_VAR(uint16_t, 0xa55ce8);
    GAME_VAR(uint16_t, 0xa55ce8) = (uint16_t)(s ^ m);
}

static void StateStep_dec_5baab0(void) {
    uint32_t v = (uint32_t)GAME_VAR(uint16_t, 0xa55ce8);
    uint16_t m = (uint16_t)(((v - 1u) ^ v) & 0x1fu);
    uint16_t s = GAME_VAR(uint16_t, 0xa55ce8);
    GAME_VAR(uint16_t, 0xa55ce8) = (uint16_t)(s ^ m);
}

/* per-frame state machine step, returns 0 or 1 */
GAME_FN(0x5baab0, CDECLCALL, uint32_t, StateStep_5baab0, (uint16_t *param_1, uint32_t param_2)) {
    uint8_t buf[256];
    uint32_t state = (uint32_t)GAME_VAR(uint16_t, 0xa55ce8);
    uint32_t cs = state & 0x1fu;

    if (cs > 0x15u)
        return 1u;

    switch (cs) {
    case 0:
        StateStep_inc_5baab0();
        /* fallthrough */
    case 1: {
        uint32_t d = GAME_VAR(uint32_t, 0xa54e5c);
        uint32_t bit = (((d >> 1) & 3u) >> (param_2 & 0x1fu)) & 1u;

        if (bit != 0) {
            if (CALL_CDECL(0x5b3b90, param_2, (uint32_t)param_1) != 0) {
                uint16_t s = GAME_VAR(uint16_t, 0xa55ce8);
                s = (uint16_t)((s & 0xffebu) | 0x0bu);
                GAME_VAR(uint16_t, 0xa55ce8) = s;
                return 0;
            }
            return 1;
        } else {
            uint32_t edx = d;

            if ((GAME_VAR(uint8_t, 0xa577fa) & 0x10u) != 0) {
                uint32_t t = (~d) & 1u;
                if (param_2 == t) {
                    uint16_t s = GAME_VAR(uint16_t, 0xa55ce8);
                    s = (uint16_t)((s & 0xfff4u) | 0x14u);
                    GAME_VAR(uint16_t, 0xa55ce8) = s;
                    return 0;
                }
                edx = t;
            }

            {
                uint16_t w1 = *param_1;
                uint32_t arg0 = (edx & 0xffff0000u) | (uint32_t)w1;
                uint32_t r1 = CALL_CDECL(0x4025d0, arg0);

                if ((uint16_t)r1 < 0x15u) {
                    uint32_t v = (r1 & 0xffff0000u) | (uint32_t)(*param_1);
                    uint32_t r2 = CALL_CDECL(0x402290, v);
                    CALL_CDECL(0x5bdf40, (uint32_t)buf, 7u, r2, v);
                    CALL_CDECL(0x5bf800, (uint32_t)buf);
                    CALL_CDECL(0x5bf9a0, 1u, 0u);
                } else {
                    uint32_t v = (uint32_t)(*param_1);
                    uint32_t r2 = CALL_CDECL(0x402290, v);
                    CALL_CDECL(0x5bdf40, (uint32_t)buf, 8u, r2, v);
                    CALL_CDECL(0x5bf800, (uint32_t)buf);
                    CALL_CDECL(0x5bf9a0, 1u, 0u);
                }
            }

            StateStep_inc_5baab0();
            return 0;
        }
    }
    case 2: {
        if (GAME_VAR(uint16_t, 0xa558b4) != 0) {
            uint16_t t4 = GAME_VAR(uint16_t, 0xa57804);
            t4 = (uint16_t)(t4 & 0xfffcu);
            GAME_VAR(uint16_t, 0xa57804) = t4;

            uint16_t s = GAME_VAR(uint16_t, 0xa55ce8);
            s = (uint16_t)((s & 0xffeau) | 0x0au);
            GAME_VAR(uint16_t, 0xa55ce8) = s;
            return 0;
        }
        return 1;
    }
    case 10: {
        uint32_t r = CALL_CDECL(0x5beed0);
        if (r == 0 || (GAME_VAR(uint8_t, 0xa54e54) & 2u) != 0) {
            uint16_t t4 = GAME_VAR(uint16_t, 0xa57804);
            t4 = (uint16_t)(t4 & 0xfffeu);
            GAME_VAR(uint16_t, 0xa57804) = t4;

            uint16_t t8 = GAME_VAR(uint16_t, 0xa57808);
            t8 = (uint16_t)(t8 & 0xff00u);
            GAME_VAR(uint16_t, 0xa57808) = t8;

            CALL_CDECL(0x5bf4b0);

            if ((GAME_VAR(uint32_t, 0xa54e54) & 0x102u) != 0) {
                uint16_t s = GAME_VAR(uint16_t, 0xa55ce8);
                s = (uint16_t)((s & 0xffe1u) | 0x01u);
                GAME_VAR(uint16_t, 0xa55ce8) = s;
            }
            return 0;
        }

        if (CALL_CDECL(0x5b88d0) == 0 && (GAME_VAR(uint8_t, 0xa57804) & 1u) != 0) {
            CALL_CDECL(0x5b8910);
            if ((GAME_VAR(uint8_t, 0xa57804) & 2u) != 0)
                StateStep_inc_5baab0();
            return 0;
        }

        {
            uint32_t esi = GAME_VAR(uint32_t, 0xa55048);
            uint32_t edi = GAME_VAR(uint32_t, 0xa55044);
            uint32_t ebp = GAME_VAR(uint32_t, 0xa5504c);
            int do77 = 0;

            if (esi <= 0xfu) {
                if (esi == 0 || esi == 5 || esi == 10 || esi == 11) {
                    uint32_t a = CALL_CDECL(0x5beeb0);
                    if ((uint16_t)a != 0 && CALL_CDECL(0x5beed0) != 0)
                        do77 = 1;
                } else if (esi >= 12u && esi <= 15u) {
                    do77 = 1;
                }
            }

            if (do77) {
                uint16_t t8 = GAME_VAR(uint16_t, 0xa57808);
                t8 = (uint16_t)(t8 & 0xff00u);
                GAME_VAR(uint16_t, 0xa57808) = t8;

                uint32_t ax = CALL_CDECL(0x5baa00, (uint32_t)param_1, edi, esi, ebp);
                GAME_VAR(uint16_t, 0xa57806) = (uint16_t)ax;

                uint32_t dd = ((((uint16_t)ax != 0) ? 1u : 0u) ^
                               (uint32_t)GAME_VAR(uint8_t, 0xa57804)) & 1u;
                uint16_t t4 = GAME_VAR(uint16_t, 0xa57804);
                t4 = (uint16_t)(t4 ^ (uint16_t)dd);
                GAME_VAR(uint16_t, 0xa57804) = t4;
            }

            CALL_CDECL(0x5b88a0);

            if ((GAME_VAR(uint8_t, 0xa57804) & 1u) == 0) {
                uint16_t t8 = GAME_VAR(uint16_t, 0xa57808);
                t8 = (uint16_t)(t8 & 0xff00u);
                GAME_VAR(uint16_t, 0xa57808) = t8;
                CALL_CDECL(0x5bf4b0);
            } else {
                CALL_CDECL(0x5b8910);
            }

            if ((GAME_VAR(uint8_t, 0xa57804) & 2u) != 0)
                StateStep_inc_5baab0();
            return 0;
        }
    }
    case 11: {
        uint8_t dl = (uint8_t)(GAME_VAR(uint8_t, 0xa57804) & 0x78u);

        if (dl == 0x60u) {
            uint32_t w = (uint32_t)GAME_VAR(uint16_t, 0xa5780a);
            CALL_CDECL(0x41cea0, (w >> 8) & 1u, w >> 9);

            w = (uint32_t)GAME_VAR(uint16_t, 0xa5780a);
            {
                uint32_t idx = w >> 9;
                CALL_CDECL(0x40c940, (w >> 8) & 1u, idx - 11u, 0xffffffffu, idx);
            }

            {
                uint16_t t4 = GAME_VAR(uint16_t, 0xa57804);
                t4 = (uint16_t)(t4 & 0xfffdu);
                GAME_VAR(uint16_t, 0xa57804) = t4;
            }

            StateStep_dec_5baab0();
            return 0;
        } else {
            uint32_t w = (uint32_t)GAME_VAR(uint16_t, 0xa5780a);
            uint32_t idx = w >> 9;

            if (idx == 0 || idx == 5) {
                uint32_t dword0c = GAME_VAR(uint32_t, 0xa5780c);
                uint32_t bvar8;

                {
                    uint16_t t4 = GAME_VAR(uint16_t, 0xa57804);
                    t4 = (uint16_t)(t4 & 0xfffdu);
                    GAME_VAR(uint16_t, 0xa57804) = t4;
                }

                {
                    uint32_t ecx = (w >> 8) & 1u;
                    uint32_t eax = (dword0c & 0xffu) + idx;
                    uint32_t edi = (eax + eax * 8u) << 4;
                    uint32_t eax2 = ecx + ecx * 2u;
                    eax2 = eax2 + eax2 * 8u;
                    eax2 <<= 1;
                    eax2 -= ecx;
                    eax2 <<= 4;
                    eax2 += ecx;

                    uint8_t tbl = GAME_VAR(uint8_t, 0xa55d7a + edi + eax2 * 4u);

                    if ((tbl & 2u) == 0) {
                        bvar8 = 0;
                        {
                            uint32_t newedx = (dword0c & 0xffff0000u) | (w >> 9);
                            uint32_t ebx = ((w & 0xff01u) << 7) | 0x91u;
                            uint32_t ecx2 = (dword0c & 0xffu) + newedx;
                            CALL_CDECL(0x5b9170, ebx, ecx2, 0u, 0u);
                        }
                    } else {
                        bvar8 = 1;
                    }
                }

                dword0c = GAME_VAR(uint32_t, 0xa5780c);
                w = (uint32_t)GAME_VAR(uint16_t, 0xa5780a);

                {
                    uint32_t eaxv = ((w & 0xff00u) << 2) | bvar8;
                    eaxv <<= 21;
                    uint32_t edxv = ((dword0c & 0xffu) + (w >> 9)) << 16;
                    edxv &= 0x1f0000u;
                    uint32_t arg1 = edxv | eaxv | (uint32_t)GAME_VAR(uint16_t, 0xa57802);
                    uint32_t arg2 = (uint32_t)GAME_VAR(uint8_t, 0xa5780e);
                    CALL_CDECL(0x5ba6b0, arg1, arg2, (uint32_t)param_1, 0u);
                }

                {
                    uint16_t s = GAME_VAR(uint16_t, 0xa55ce8);
                    s = (uint16_t)((s & 0xdfffu) | 0x4000u);
                    GAME_VAR(uint16_t, 0xa55ce8) = s;
                }
                return 1;
            } else if (idx == 0xbu) {
                CALL_CDECL(0x59fd60, 1u, 1u, (uint32_t)param_1);
                if ((GAME_VAR(uint8_t, 0xa57804) & 2u) != 0)
                    return 0;

                {
                    uint16_t s = GAME_VAR(uint16_t, 0xa55ce8);
                    s = (uint16_t)((s & 0xdfffu) | 0x4000u);
                    GAME_VAR(uint16_t, 0xa55ce8) = s;
                }
                return 1;
            } else {
                uint16_t s = GAME_VAR(uint16_t, 0xa55ce8);
                s = (uint16_t)((s & 0xdfffu) | 0x4000u);
                GAME_VAR(uint16_t, 0xa55ce8) = s;
                return 1;
            }
        }
    }
    case 20: {
        CALL_CDECL(0x5bd090, 0xf054u, (uint32_t)param_1, 0x14u);

        {
            uint32_t v = GAME_VAR(uint32_t, 0xa58260);
            uint16_t s = GAME_VAR(uint16_t, 0xa55ce8);
            s = (uint16_t)(s & 0xbfffu);
            GAME_VAR(uint16_t, 0xa55ce8) = s;
            v &= 0xfffffbffu;
            GAME_VAR(uint32_t, 0xa58260) = v;
        }

        StateStep_inc_5baab0();
        return 0;
    }
    case 21:
        return (GAME_VAR(uint32_t, 0xa58260) >> 10) & 1u;
    default:
        break;
    }
    return 1u;
}
