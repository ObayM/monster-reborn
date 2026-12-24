#include "../decomp.h"

static void StorePair64At(uint8_t *gf, uint32_t off, uint64_t v) {
    *(volatile uint32_t *)(gf + off) = (uint32_t)v;
    *(volatile uint32_t *)(gf + off + 4) = (uint32_t)(v >> 32);
}

/* Rebuilds and appends card/action entries for the currently selected field state */
GAME_FN(0x40e260, THISCALL, void, sub_40e260, (uint8_t *self, uint8_t *param2)) {
    uint8_t *gf = (uint8_t *)guest_frame();
    uint32_t g = GAME_VAR(uint32_t, 0x5f2fdc);

    *(volatile uint32_t *)(gf + 0x18) = (uint32_t)self;
    if (g == 0) return;

    uint32_t outp = CALL_THIS(0x418b50, g, (uint16_t *)(gf + 0x8));
    uint16_t raw = *(uint16_t *)outp;
    *(uint32_t *)(self + 0x128) = 0;
    *(volatile uint16_t *)(gf + 0x2c) = raw;

    uint32_t u10 = (raw >> 1) & 0x1f;
    uint32_t A = ((raw >> 6) & 0xff) + u10;
    uint32_t B = raw & 1;

    *(volatile uint32_t *)(gf + 0x8) = A;
    *(volatile uint32_t *)(gf + 0xc) = B;

    if ((int32_t)A > 10) return;

    uint32_t C = A * 0x90u + B * 0xd44u;
    *(volatile uint32_t *)(gf + 0x14) = C;
    if ((*(uint32_t *)(0x00a55d74u + C) & 0xfffu) == 0) return;

    uint32_t outer, inner, i, col, j;

    if (u10 == 0) {
        for (outer = 0; outer < 2; outer++) {
            for (inner = 0; inner < 5; inner++) {
                if (CALL_CDECL(0x56f5c0, B, A, outer, inner) != 0) {
                    uint64_t v = CALL_CDECL64(0x45c140, outer, inner, 0);
                    StorePair64At(gf, 0x30, v);
                    CALL_THIS(0x40e1f0, self, param2, (uint32_t *)(gf + 0x30), 5);
                }
            }
        }

        if ((*(uint8_t *)(0x00a55d7au + C) & 2) != 0) {
            if ((CALL_CDECL(0x56f6d0, B, A) & 0xffffu) == 1) {
                for (outer = 0; outer < 2; outer++) {
                    for (inner = 5; inner <= 10; inner++) {
                        uint8_t *base = (uint8_t *)(0x00a560d0u + (outer & 1u) * 0xd44u +
                                                    (inner - 5u) * 0x90u);
                        uint32_t idx = *(uint16_t *)(base - 0x8c) & 0xfffu;
                        if ((CALL_CDECL(0x4022e0, idx) & 0xffffu) == 0x148u) {
                            uint32_t w = *(uint16_t *)(base - 0x86);
                            if ((w & 2u) != 0) {
                                uint32_t d = *(uint32_t *)base;
                                uint32_t cond = (w >> 1) & ~(d >> 5) & ~(d >> 1) & 1u;
                                if (cond != 0) {
                                    uint64_t v = CALL_CDECL64(0x45c140, outer, inner, 0);
                                    StorePair64At(gf, 0x30, v);
                                    CALL_THIS(0x40e1f0, self, param2, (uint32_t *)(gf + 0x30), 2);
                                }
                            }
                        }
                    }
                }
            }
        }

        {
            uint32_t cid = *(uint16_t *)(0x00a55d74u + C) & 0xfffu;
            uint32_t cidRet = CALL_CDECL(0x4022e0, cid);
            uint32_t flag = ((uint16_t)cidRet == 0x536u) ? 1u : 0u;
            uint32_t sRet = CALL_CDECL(0x5699c0, 0x536);
            uint32_t diff = sRet - flag;
            if ((int32_t)diff > 0) {
                uint64_t v = CALL_CDECL64(0x45c140, B, A, 0);
                StorePair64At(gf, 0x30, v);
                CALL_THIS(0x40e1f0, self, param2, (uint32_t *)(gf + 0x30), 4);
            }
        }

        {
            int32_t idx = (int32_t)CALL_CDECL(0x56f430, B, A);
            if (idx >= 0) {
                uint64_t v = CALL_CDECL64(0x45c140, (uint32_t)idx, 10, 0);
                StorePair64At(gf, 0x30, v);
                CALL_THIS(0x40e1f0, self, param2, (uint32_t *)(gf + 0x30), 3);
            }
        }
    } else if (u10 == 10) {
        for (outer = 0; outer < 2; outer++) {
            for (inner = 0; inner < 5; inner++) {
                uint8_t *base = (uint8_t *)(0x00a55d74u + (outer & 1u) * 0xd44u +
                                            inner * 0x90u);
                if ((*(uint32_t *)base & 0xfffu) != 0 &&
                    (*(uint8_t *)(base + 6) & 2) != 0) {
                    int32_t idx = (int32_t)CALL_CDECL(0x56f430, outer, inner);
                    if (idx >= 0) {
                        uint64_t v = CALL_CDECL64(0x45c140, outer, inner, 0);
                        StorePair64At(gf, 0x30, v);
                        CALL_THIS(0x40e1f0, self, param2, (uint32_t *)(gf + 0x30), 3);
                    }
                }
            }
        }
    }

    {
        for (i = 0; i < (uint32_t)(*(volatile uint16_t *)(0x00a55d7eu + C)); i++) {
            uint8_t *p = (uint8_t *)(0x00a55dc0u + C + i * 2u);
            uint8_t ctrl = *p;
            uint32_t lowNib = ctrl & 0xfu;
            uint16_t w = *(uint16_t *)(p - 0x40);
            uint32_t L = w & 0xffu;
            uint32_t H = (w >> 8) & 0xffu;

            *(volatile uint32_t *)(gf + 0x24) = i;

            if (!(lowNib == 1 || lowNib == 2 || lowNib == 4 ||
                  lowNib == 5 || lowNib == 6)) {
                continue;
            }

            {
                uint8_t *taddr = (uint8_t *)(0x00a55d74u + H * 0x90u +
                                             (L & 1u) * 0xd44u);
                if ((*(uint32_t *)taddr & 0xfffu) == 0) continue;

                if (A < 5) {
                    uint32_t sel = 2;
                    uint32_t id = CALL_CDECL(0x4022e0,
                                            *(uint16_t *)taddr & 0xfffu);
                    uint16_t ax = (uint16_t)id;
                    if (ax == 0x52u) {
                        sel = 5;
                    } else if (ax == 0x2d9u || ax == 0x534u) {
                        sel = 4;
                    }
                    *(volatile uint32_t *)(gf + 0x28) = sel;
                }

                if (lowNib == 2 || lowNib == 6) {
                    uint32_t sel = *(volatile uint32_t *)(gf + 0x28);
                    if (H >= 5) sel = 2;
                    {
                        uint64_t v = CALL_CDECL64(0x45c140, L, H, 0);
                        *(volatile uint32_t *)(gf + 0x1c) = (uint32_t)v;
                        *(volatile uint32_t *)(gf + 0x20) = (uint32_t)(v >> 32);
                        CALL_THIS(0x40e1f0, self, param2,
                                  (uint32_t *)(gf + 0x1c), sel);
                    }
                } else {
                    uint32_t sel = *(volatile uint32_t *)(gf + 0x28);
                    if (H >= 5) sel = 1;
                    {
                        uint64_t v = CALL_CDECL64(0x45c140, L, H, 0);
                        StorePair64At(gf, 0x30, v);
                        CALL_THIS(0x40e1f0, self, param2,
                                  (uint32_t *)(gf + 0x30), sel);
                    }
                }
            }
        }
    }

    {
        for (outer = 0; outer < 2; outer++) {
            for (col = 0; col <= 10; col++) {
                uint8_t *paddr = (uint8_t *)(0x00a55d7eu +
                                             (outer & 1u) * 0xd44u +
                                             col * 0x90u);

                if ((*(uint32_t *)(paddr - 0xa) & 0xfffu) == 0) continue;

                for (j = 0; j < (uint32_t)(*(volatile uint16_t *)paddr); j++) {
                    uint8_t *ep = paddr + 0x42u + j * 2u;
                    uint8_t ctrl = *ep;
                    uint32_t lowNib = ctrl & 0xfu;
                    uint16_t wdi = *(uint16_t *)(ep - 0x40);

                    uint64_t v = CALL_CDECL64(0x45c140, outer, col, 0);
                    StorePair64At(gf, 0x30, v);

                    if (A < 5) {
                        uint32_t sel = 2;
                        uint32_t id = CALL_CDECL(0x4022e0,
                                                *(uint16_t *)(0x00a55d74u + C) & 0xfffu);
                        uint16_t ax = (uint16_t)id;
                        if (ax == 0x52u) {
                            sel = 5;
                        } else if (ax == 0x2d9u || ax == 0x534u) {
                            sel = 4;
                        }
                        *(volatile uint32_t *)(gf + 0x2c) = sel;
                    }

                    if (lowNib == 1 || lowNib == 4 || lowNib == 5) {
                        uint16_t expected = (uint16_t)(((A & 0xffu) << 8) | (B & 0xffu));
                        if (wdi == expected) {
                            uint32_t sel;
                            if (A >= 5) sel = 1;
                            else sel = *(volatile uint32_t *)(gf + 0x2c);
                            CALL_THIS(0x40e1f0, self, param2,
                                      (uint32_t *)(gf + 0x30), sel);
                        }
                    } else if (lowNib == 2 || lowNib == 6) {
                        uint16_t expected = (uint16_t)(((A & 0xffu) << 8) | (B & 0xffu));
                        if (wdi == expected) {
                            uint32_t sel;
                            if (A >= 5) sel = 2;
                            else sel = *(volatile uint32_t *)(gf + 0x2c);
                            CALL_THIS(0x40e1f0, self, param2,
                                      (uint32_t *)(gf + 0x30), sel);
                        }
                    }
                }

                if ((*(uint8_t *)(paddr - 4) & 2) != 0) {
                    if ((CALL_CDECL(0x56f6d0, outer, col) & 0xffffu) == 1) {
                        uint32_t cid = *(uint16_t *)(0x00a55d74u + C) & 0xfffu;
                        uint32_t id = CALL_CDECL(0x4022e0, cid);
                        if ((uint16_t)id == 0x148u &&
                            (*(uint8_t *)(0x00a55d7au + C) & 2) != 0 &&
                            (*(uint8_t *)(0x00a55e00u + C) & 0x20) == 0) {
                            uint64_t v = CALL_CDECL64(0x45c140, outer, col, 0);
                            StorePair64At(gf, 0x38, v);
                            CALL_THIS(0x40e1f0, self, param2,
                                      (uint32_t *)(gf + 0x38), 2);
                        }
                    }
                }

                if (CALL_CDECL(0x56f5c0, outer, col, B, A) != 0) {
                    uint64_t v = CALL_CDECL64(0x45c140, outer, col, 0);
                    StorePair64At(gf, 0x40, v);
                    CALL_THIS(0x40e1f0, self, param2,
                              (uint32_t *)(gf + 0x40), 5);
                }
            }
        }
    }
}
