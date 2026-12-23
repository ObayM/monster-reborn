#include "../decomp.h"

/* iterates over entry stacks, matches card types, and posts selection/event calls to the board */
GAME_FN(0x577280, CDECLCALL, void, sub_577280, (uint32_t *param_1, uint32_t param_2, int32_t param_3, uint32_t param_4)) {
    uint8_t *base = (uint8_t *)0x00a55d74u;
    uint32_t id = *param_1 & 0xfffu;
    uint32_t uVar12 = (param_4 >> 1) & 1u;
    param_4 = param_4 & 0x10000u;
    uint32_t ct = CALL_CDECL(0x4022e0, id) & 0xffffu;

    if (ct > 0x488u) {
        if (ct == 0x5f8u || (ct > 0x604u && ct <= 0x608u)) {
            if (param_3 >= 5) {
                if (CALL_CDECL(0x5699a0, param_2, 0x5f8u) != 0) {
                    uint32_t off, i;
                    for (i = 5, off = 0x2d0u; off < 0x5a0u; i++, off += 0x90u) {
                        if (i != (uint32_t)param_3) {
                            uint8_t *e = base + (param_2 & 1u) * 0xd44u + off;
                            if ((*(uint32_t *)e & 0xfffu) != 0 && (*(uint8_t *)(e + 6) & 2u) != 0) {
                                uint32_t c2 = CALL_CDECL(0x4022e0, *(uint16_t *)e & 0xfffu) & 0xffffu;
                                if (c2 == 0x5f8u || (c2 > 0x604u && c2 <= 0x608u)) {
                                    uint32_t v = CALL_CDECL(0x402460, 0x5f8u) & 0xffffu;
                                    CALL_CDECL(0x576b30, param_2, i, 0xe, param_4 + 2u, v);
                                }
                            }
                        }
                    }
                }
            }
        }
        goto LAB_57755e;
    }

    if (ct == 0x488u) {
        if (uVar12 == 0) goto LAB_57755e;
    } else if (ct == 0x3bau) {
        if (uVar12 != 0) {
            uint32_t p, i;
            for (p = 0; p < 2; p++) {
                for (i = 0; i < 5; i++) {
                    uint8_t *e = base + (p & 1u) * 0xd44u + i * 0x90u;
                    if ((*(uint8_t *)(e + 6) & 2u) != 0 &&
                        CALL_CDECL(0x5675f0, *(uint16_t *)e & 0xfffu) != 0) {
                        uint32_t d = *(uint32_t *)e;
                        uint32_t a = d & 0xfffu;
                        uint32_t b = ((d >> 12) & 1u) + ((d >> 24) & 0x7fu) * 2u;
                        if (CALL_CDECL(0x56b440, a, b) == 0) {
                            CALL_CDECL(0x576b30, p, i, 0xe, (p != param_2 ? 1u : 0u) + 2u + param_4, id);
                        }
                    }
                }
            }
        }
        goto LAB_57755e;
    } else if (ct != 0x447u) {
        goto LAB_57755e;
    }

    {
        uint32_t p = param_2;
        uint32_t sl = (uint32_t)param_3;
        uint8_t *e = base + (p & 1u) * 0xd44u + sl * 0x90u;
        if ((*(uint32_t *)e & 0xfffu) == id) {
            uint32_t f8c = *(uint32_t *)(e + 0x8c);
            uint32_t f6 = *(uint8_t *)(e + 6);
            if ((((f6 >> 1) & ~(f8c >> 5) & ~(f8c >> 1)) & 1u) != 0) {
                uint32_t r = CALL_CDECL(0x56b250, p, sl);
                if ((r & 0xffffu) != 0xffffu) {
                    uint32_t rp = r & 0xffu;
                    uint32_t rs = (r >> 8) & 0xffu;
                    uint8_t *e2 = base + (rp & 1u) * 0xd44u + rs * 0x90u;
                    if ((*(uint32_t *)e2 & 0xfffu) != 0 && (*(uint8_t *)(e2 + 6) & 2u) != 0) {
                        CALL_CDECL(0x576b30, rp, rs, 0xe, (rp != p ? 1u : 0u) + 2u + param_4, id);
                    }
                }
            }
        }
    }

LAB_57755e:
    if (param_3 == 10) {
        uint8_t *e = base + (param_2 & 1u) * 0xd44u + 10u * 0x90u;
        if ((*(uint8_t *)(e + 6) & 2u) != 0) {
            uint32_t other = (-1u - param_2) & 1u;
            uint8_t *e2 = base + other * 0xd44u + 10u * 0x90u;
            int doEvent;
            if ((*(uint32_t *)e2 & 0xfffu) == 0 || (*(uint8_t *)(e2 + 6) & 2u) == 0) {
                doEvent = 1;
            } else {
                uint32_t bit = 1u << ((0x1au - (param_2 << 4)) & 31u);
                doEvent = (GAME_VAR(uint32_t, 0x00a577f0) & bit) != 0;
            }
            if (doEvent) {
                CALL_CDECL(0x5b9170, (param_2 != 0 ? 0x8000u : 0u) | 0x11u, 0, 0, 0);
                if ((CALL_CDECL(0x4022e0, id) & 0xffffu) == 0x14du) {
                    uint32_t p, i;
                    for (p = 0; p < 2; p++) {
                        for (i = 5; i <= 10; i++) {
                            uint8_t *e3 = base + (p & 1u) * 0xd44u + i * 0x90u;
                            if ((CALL_CDECL(0x4022e0, *(uint16_t *)e3 & 0xfffu) & 0xffffu) == 0x58fu &&
                                (*(uint8_t *)(e3 + 6) & 2u) != 0 &&
                                (*(uint8_t *)(e3 + 0x8c) & 0x20u) == 0) {
                                uint32_t v = CALL_CDECL(0x402460, 0x58fu) & 0xffffu;
                                CALL_CDECL(0x576b30, p, i, 0xe, (p != param_2 ? 1u : 0u) + 2u + param_4, v);
                            }
                        }
                    }
                }
            }
        }
    }

    {
        uint8_t *ptr = (uint8_t *)param_1 + 0x4cu;
        uint32_t idx = 0;
        if (*(uint16_t *)((uint8_t *)param_1 + 0xau) == 0) return;
        for (;;) {
            uint8_t tb = *ptr;
            uint16_t w = *(uint16_t *)(ptr - 0x40);
            uint32_t type = tb & 0xfu;
            uint32_t edi = w & 0xffu;
            uint32_t esi = (w >> 8) & 0xffu;
            int callZero = 0;

            if (type == 1 || type == 4 || type == 5) {
                uint8_t *e = base + (edi & 1u) * 0xd44u + esi * 0x90u;
                if ((*(uint32_t *)e & 0xfffu) != 0) {
                    callZero = 1;
                }
            } else if (type == 2 || type == 6 || type == 7 || type == 8) {
                uint8_t *e = base + (edi & 1u) * 0xd44u + esi * 0x90u;
                uint32_t c2 = CALL_CDECL(0x4022e0, *(uint16_t *)e & 0xfffu) & 0xffffu;
                if (c2 > 0x4dcu) {
                    if (c2 == 0x589u && (*(uint8_t *)(e + 0x8c) & 0x20u) == 0) {
                        callZero = 1;
                    }
                } else if (c2 == 0x4dcu) {
                    if ((*(uint8_t *)(e + 0x8c) & 0x20u) == 0) {
                        callZero = 1;
                    }
                } else if (c2 == 0x15cu || c2 == 0x447u) {
                    if ((*(uint8_t *)(e + 0x8c) & 0x20u) == 0 && uVar12 != 0) {
                        callZero = 1;
                    }
                }
            }

            if (callZero) {
                CALL_CDECL(0x576b30, edi, esi, 0xe, param_4 + 2u, 0);
            }

            idx++;
            ptr += 2;
            uint32_t cnt = *(uint16_t *)((uint8_t *)param_1 + 0xau);
            if (!((int32_t)idx < (int32_t)cnt)) break;
        }
    }
}
