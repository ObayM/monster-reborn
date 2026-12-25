#include "../decomp.h"

/* Surface-to-surface blit with pixel-format conversion; dispatches on the two surfaces' format codes at +0x74 */

#define BLIT_FLAG_(o) (*(uint8_t *)&(o)[0])

static void Blit_Copy16_4ad9c0(uint8_t *dsurf, uint8_t *ssurf, int32_t *o) {
    int32_t dpitch = FIELD(int32_t, dsurf, 8);
    int32_t spitch = FIELD(int32_t, ssurf, 8);
    int32_t h = o[8] - o[6];
    int32_t w = o[7] - o[5];
    int32_t sadv = spitch + (o[1] - o[3]) * 2;
    int32_t dadv = dpitch - w * 2;
    uint8_t *sp = FIELD(uint8_t *, ssurf, 4) + spitch * o[2] + o[1] * 2;
    uint8_t *dp = FIELD(uint8_t *, dsurf, 4) + dpitch * o[6] + o[5] * 2;

    if (BLIT_FLAG_(o) != 0) {
        uint8_t odd = (uint8_t)o[5] & 1;
        int32_t n = w;
        if (odd) n = w - 1;
        int32_t rem = n & 7;
        uint8_t tail = (uint8_t)rem & 1;
        int32_t dw = rem >> 1;
        int32_t blocks = n >> 3;
        if (h > 0) {
            int32_t r = h;
            do {
                if (odd) {
                    FIELD(uint16_t, dp, 0) = FIELD(uint16_t, sp, 0);
                    dp += 2; sp += 2;
                }
                if (blocks > 0) {
                    int32_t k = blocks;
                    do {
                        FIELD(uint32_t, dp, 0) = FIELD(uint32_t, sp, 0);
                        FIELD(uint32_t, dp, 4) = FIELD(uint32_t, sp, 4);
                        FIELD(uint32_t, dp, 8) = FIELD(uint32_t, sp, 8);
                        FIELD(uint32_t, dp, 12) = FIELD(uint32_t, sp, 12);
                        sp += 16; dp += 16;
                    } while (--k);
                }
                if (dw > 0) {
                    int32_t k = dw;
                    do {
                        FIELD(uint32_t, dp, 0) = FIELD(uint32_t, sp, 0);
                        sp += 4; dp += 4;
                    } while (--k);
                }
                if (tail) {
                    FIELD(uint16_t, dp, 0) = FIELD(uint16_t, sp, 0);
                    dp += 2; sp += 2;
                }
                sp += sadv;
                dp += dadv;
            } while (--r);
        }
    } else {
        if (h > 0) {
            uint32_t ey = (uint32_t)o[17];
            int32_t r = h;
            do {
                ey += (uint32_t)o[18];
                if ((int32_t)ey >= 0) {
                    sp += spitch;
                    ey -= (uint32_t)o[19];
                }
                uint8_t *rowsp = sp;
                if (w > 0) {
                    uint8_t *dd = dp;
                    uint32_t ex = (uint32_t)o[13];
                    int32_t k = w;
                    do {
                        ex += (uint32_t)o[14];
                        if ((int32_t)ex >= 0) {
                            sp += 2;
                            ex -= (uint32_t)o[15];
                        }
                        FIELD(uint16_t, dd, 0) = FIELD(uint16_t, sp, 0);
                        sp += o[16] * 2;
                        dd += 2;
                    } while (--k);
                }
                sp = rowsp + spitch * o[20];
                dp += dpitch;
            } while (--r);
        }
    }
}

static void Blit_PerPixel_4ad9c0(uint32_t fn, int32_t ds, uint8_t *dsurf, uint8_t *ssurf, int32_t *o) {
    int32_t spitch = FIELD(int32_t, ssurf, 8);
    int32_t dpitch = FIELD(int32_t, dsurf, 8);
    int32_t w = o[7] - o[5];
    int32_t h = o[8] - o[6];
    uint8_t *sp = FIELD(uint8_t *, ssurf, 4) + spitch * o[2] + o[1] * 2;
    uint8_t *dp = FIELD(uint8_t *, dsurf, 4) + dpitch * o[6] + o[5] * ds;
    int32_t i;

    if (BLIT_FLAG_(o) != 0) {
        int32_t rem = w & 7;
        int32_t nb = w >> 3;
        int32_t sadv = spitch + (rem + o[1] - o[3]) * 2;
        int32_t dadv = dpitch + (rem - w) * ds;
        if (h > 0) {
            int32_t r = h;
            do {
                if (nb > 0) {
                    int32_t k = nb;
                    do {
                        for (i = 0; i < 8; i++)
                            CALL_THIS(fn, (uint32_t)(uintptr_t)(dp + i * ds), (uint32_t)(uintptr_t)(sp + i * 2));
                        dp += 8 * ds;
                        sp += 16;
                    } while (--k);
                }
                if (rem > 0) {
                    for (i = 0; i < rem; i++)
                        CALL_THIS(fn, (uint32_t)(uintptr_t)(dp + i * ds), (uint32_t)(uintptr_t)(sp + i * 2));
                }
                dp += dadv;
                sp += sadv;
            } while (--r);
        }
    } else {
        if (h > 0) {
            uint32_t ey = (uint32_t)o[17];
            int32_t r = h;
            do {
                ey += (uint32_t)o[18];
                if ((int32_t)ey >= 0) {
                    sp += spitch;
                    ey -= (uint32_t)o[19];
                }
                uint8_t *rowsp = sp;
                uint8_t *s2 = sp;
                uint8_t *dd = dp;
                uint32_t ex = (uint32_t)o[13];
                if (w > 0) {
                    int32_t k = w;
                    do {
                        ex += (uint32_t)o[14];
                        if ((int32_t)ex >= 0) {
                            s2 += 2;
                            ex -= (uint32_t)o[15];
                        }
                        CALL_THIS(fn, (uint32_t)(uintptr_t)dd, (uint32_t)(uintptr_t)s2);
                        s2 += o[16] * 2;
                        dd += ds;
                    } while (--k);
                }
                sp = rowsp + spitch * o[20];
                dp += dpitch;
            } while (--r);
        }
    }
}

GAME_FN(0x4ad9c0, THISCALL, uint32_t, Surface_BlitConvert, (uint8_t *self, uint8_t *src, int32_t x, int32_t y, uint32_t srcRect, uint32_t sizePtr, uint32_t clipRect)) {
    uint32_t kind = 0, fn = 0, a1 = 0, a3 = 0;
    int32_t ds = 0;
    int32_t o[21];
    uint32_t s, t;

    if (CALL(Surface_Lock, self) != 0)
        return 1;
    if (src == 0) {
        CALL(Surface_Unlock, self);
        return 1;
    }
    if (CALL(Surface_Lock, src) != 0) {
        CALL(Surface_Unlock, self);
        return 1;
    }

    s = FIELD(uint32_t, src, 0x74);
    t = FIELD(uint32_t, self, 0x74);

#define PX_(f, d) do { kind = 2; fn = (f); ds = (d); } while (0)
/* where a1/a3 is 0 the original passes an empty by-value tag full of stack junk */
#define EX_(f, x1, x3) do { kind = 3; fn = (f); a1 = (x1) ? (uint32_t)(uintptr_t)self : 0; a3 = (x3) ? (uint32_t)(uintptr_t)self : 0; } while (0)

    switch (s) {
    case 3:
        switch (t) {
        case 3: kind = 1; break;
        case 4: PX_(AT_Pixel555_From565, 2); break;
        case 5: PX_(AT_Pixel24_Bgr565, 3); break;
        case 6: PX_(AT_Pixel24_From565, 3); break;
        case 7: PX_(AT_Pixel32_Bgr565, 4); break;
        case 8: PX_(AT_Pixel32_From565, 4); break;
        case 10: PX_(AT_Pixel16A_SetOpaque, 4); break;
        }
        break;
    case 4:
        switch (t) {
        case 2: PX_(AT_Pixel8_From555, 1); break;
        case 3: PX_(AT_Pixel565_From555, 2); break;
        case 4: kind = 1; break;
        case 5: PX_(AT_Pixel24_Bgr555, 3); break;
        case 6: EX_(AT_Blit_0x4b4170, 1, 0); break;
        case 7: EX_(AT_Blit_0x4b4580, 1, 1); break;
        case 8: EX_(AT_Blit_0x4b49b0, 1, 1); break;
        case 0xb: EX_(AT_Blit_0x4b4de0, 1, 1); break;
        }
        break;
    case 5:
        switch (t) {
        case 3: EX_(AT_Blit_0x4b50c0, 0, 1); break;
        case 4: EX_(AT_Blit_0x4b5500, 0, 1); break;
        case 5: EX_(AT_Blit_0x4b5930, 0, 0); break;
        case 6: EX_(AT_Blit_0x4b5c70, 0, 0); break;
        case 7: EX_(AT_Blit_0x4b5fe0, 0, 1); break;
        case 8: EX_(AT_Blit_0x4b63c0, 0, 1); break;
        case 0xc: EX_(AT_Blit_0x4b6790, 0, 1); break;
        }
        break;
    case 6:
        switch (t) {
        case 3: EX_(AT_Blit_0x4b6b70, 0, 1); break;
        case 4: EX_(AT_Blit_0x4b6fb0, 0, 1); break;
        case 5: EX_(AT_Blit_0x4b73e0, 0, 0); break;
        case 6: EX_(AT_Blit_0x4b7750, 0, 0); break;
        case 7: EX_(AT_Blit_0x4b7a90, 0, 1); break;
        case 8: EX_(AT_Blit_0x4b7e70, 0, 1); break;
        case 0xc: EX_(AT_Blit_0x4b8240, 0, 1); break;
        case 0xd: EX_(AT_Blit_0x4b8620, 0, 1); break;
        }
        break;
    case 7:
        switch (t) {
        case 3: EX_(AT_Blit_0x4bfd00, 1, 1); break;
        case 4: EX_(AT_Blit_0x4c0130, 1, 1); break;
        case 5: EX_(AT_Blit_0x4b89f0, 1, 0); break;
        case 6: EX_(AT_Blit_0x4b8d40, 1, 0); break;
        case 7: EX_(AT_Blit_0x4ba020, 1, 1); break;
        case 8: EX_(AT_Blit_0x4c0940, 1, 1); break;
        case 0xc: EX_(AT_Blit_0x4b9090, 1, 1); break;
        }
        break;
    case 8:
        switch (t) {
        case 3: EX_(AT_Blit_0x4b9470, 1, 1); break;
        case 4: EX_(AT_Blit_0x4b98a0, 1, 1); break;
        case 5: EX_(AT_Blit_0x4b9cd0, 1, 0); break;
        case 6: EX_(AT_Blit_0x4c11b0, 1, 0); break;
        case 7: EX_(AT_Blit_0x4c1500, 1, 1); break;
        case 8: EX_(AT_Blit_0x4ba020, 1, 1); break;
        case 0xc: EX_(AT_Blit_0x4ba2c0, 1, 1); break;
        case 0xd: EX_(AT_Blit_0x4ba6a0, 1, 1); break;
        }
        break;
    case 10:
        switch (t) {
        case 3: EX_(AT_Blit_0x4baa70, 1, 1); break;
        case 4: EX_(AT_Blit_0x4baed0, 1, 1); break;
        case 5: EX_(AT_Blit_0x4bb330, 1, 0); break;
        case 6: EX_(AT_Blit_0x4bb740, 1, 0); break;
        case 7: EX_(AT_Blit_0x4bbb50, 1, 1); break;
        case 8: EX_(AT_Blit_0x4bbf70, 1, 1); break;
        case 10: EX_(AT_Blit_0x4bf0d0, 1, 1); break;
        case 0xb: EX_(AT_Blit_0x4bc390, 1, 1); break;
        case 0xc: EX_(AT_Blit_0x4bc870, 1, 1); break;
        case 0xd: EX_(AT_Blit_0x4bcd00, 1, 1); break;
        }
        break;
    case 0xb:
        switch (t) {
        case 3: EX_(AT_Blit_0x4bd1a0, 1, 1); break;
        case 4: EX_(AT_Blit_0x4bd600, 1, 1); break;
        case 5: EX_(AT_Blit_0x4bda60, 1, 0); break;
        case 6: EX_(AT_Blit_0x4bde70, 1, 0); break;
        case 7: EX_(AT_Blit_0x4be280, 1, 1); break;
        case 8: EX_(AT_Blit_0x4be6b0, 1, 1); break;
        case 10: EX_(AT_Blit_0x4beae0, 1, 1); break;
        case 0xb: EX_(AT_Blit_0x4bf0d0, 1, 1); break;
        case 0xc: EX_(AT_Blit_0x4bf3d0, 1, 1); break;
        case 0xd: EX_(AT_Blit_0x4bf860, 1, 1); break;
        }
        break;
    case 0xc:
        switch (t) {
        case 3: EX_(AT_Blit_0x4bfd00, 1, 1); break;
        case 4: EX_(AT_Blit_0x4c0130, 1, 1); break;
        case 5: EX_(AT_Blit_0x4b89f0, 1, 0); break;
        case 6: EX_(AT_Blit_0x4b8d40, 1, 0); break;
        case 7: EX_(AT_Blit_0x4c0560, 1, 1); break;
        case 8: EX_(AT_Blit_0x4c0940, 1, 1); break;
        case 10: EX_(AT_Blit_0x4c0d10, 1, 1); break;
        case 0xb: EX_(AT_Blit_0x4ad0e0, 1, 1); break;
        case 0xc: EX_(AT_Blit_0x4ba020, 1, 1); break;
        case 0xd: EX_(AT_Blit_0x4ad580, 1, 1); break;
        }
        break;
    case 0xd:
        switch (t) {
        case 3: EX_(AT_Blit_0x4b9470, 1, 1); break;
        case 4: EX_(AT_Blit_0x4b98a0, 1, 1); break;
        case 5: EX_(AT_Blit_0x4b9cd0, 1, 0); break;
        case 6: EX_(AT_Blit_0x4c11b0, 1, 0); break;
        case 7: EX_(AT_Blit_0x4c1500, 1, 1); break;
        case 8: EX_(AT_Blit_0x4c18e0, 1, 1); break;
        case 10: EX_(AT_Blit_0x4c1cb0, 1, 1); break;
        case 0xb: EX_(AT_Blit_0x4c2160, 1, 1); break;
        case 0xc: EX_(AT_Blit_0x4c2610, 1, 1); break;
        case 0xd: EX_(AT_Blit_0x4ba020, 1, 1); break;
        }
        break;
    default:
        kind = 5;
        break;
    }

#undef PX_
#undef EX_

    if (kind == 0) {
        CALL(Surface_Unlock, src);
        CALL(Surface_Unlock, self);
        return 2;
    }

    if (kind == 5) {
        CALL(Surface_Unlock, src);
        CALL(Surface_Unlock, self);
    } else if (kind == 3) {
        CALL_CDECL(fn, a1, (uint32_t)(uintptr_t)(src + 0xc), a3, (uint32_t)(uintptr_t)(self + 0xc),
                           (uint32_t)(uintptr_t)self, (uint32_t)x, (uint32_t)y, srcRect, sizePtr, clipRect);
    } else {
        uint8_t *dsurf = self + 0xc;
        uint8_t *ssurf = src + 0xc;
        if (CALL(Blit_ClipSetup, (uint32_t)(uintptr_t)dsurf, (uint32_t)(uintptr_t)ssurf, (uint32_t)x, (uint32_t)y,
                       (uint32_t)(uintptr_t)o, srcRect, sizePtr, clipRect) == 0) {
            if (kind == 1)
                Blit_Copy16_4ad9c0(dsurf, ssurf, o);
            else
                Blit_PerPixel_4ad9c0(fn, ds, dsurf, ssurf, o);
        }
    }

    CALL(Surface_Unlock, src);
    CALL(Surface_Unlock, self);
    return 0;
}
