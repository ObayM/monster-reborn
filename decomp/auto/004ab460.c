#include "../decomp.h"

/* Blits a surface into this object according to its mode (10..13), then finishes with 4ac2b0 and releases the temporaries */
GAME_FN(0x4ab460, THISCALL, uint32_t, Surface_LoadWithAlpha, (uint8_t *self, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4)) {
    uint32_t args[4];
    uint32_t tmp[4] = {0, 0, 0, 0};
    uint32_t A[3] = {0, 0, 0};
    uint32_t v50 = 0, v58 = 0;
    uint32_t bs[21] = {0};
    uint32_t rc;
    uint32_t ebx;
    uint32_t mode;

    args[0] = a1; args[1] = a2; args[2] = a3; args[3] = a4;

    CALL(CanvasRef_Construct, A);
    CALL(Canvas_SetUseDib, A[2], 1);
    CALL(String_CopyConstruct, tmp, (uint32_t)args);
    rc = CALL(ImageLoader_Load, A, tmp[0], tmp[1], tmp[2], tmp[3], 0);
    if (rc != 0) {
        CALL(CanvasRef_Destruct, A);
        CALL(String_Tidy, (uint32_t)args, 1);
        return rc;
    }

    CALL(Canvas_GetSize, A[2], (uint32_t)&v50, (uint32_t)&v58);
    {
        uint32_t vt = *(uint32_t *)self;
        CALL_THIS(*(uint32_t *)(vt + 0xe0), (uint32_t)self, v50, v58, 1, 0);
    }
    rc = CALL(Surface_Lock, (uint32_t)self);
    if (rc == 0) {
        ebx = A[2] + 0x2c;
        mode = FIELD(uint32_t, self, 0x74);
        if (*(uint8_t *)ebx == 0) {
            CALL(Surface_Unlock, (uint32_t)self);
            CALL(CanvasRef_Destruct, A);
            CALL(String_Tidy, (uint32_t)args, 1);
            return 1;
        }
    } else {
        CALL(CanvasRef_Destruct, A);
        CALL(String_Tidy, (uint32_t)args, 1);
        return 1;
    }

    switch (mode - 10) {
    case 0: {
        uint32_t dstobj = (uint32_t)self + 0xc;
        int r = (int)CALL(Blit_ClipSetup, dstobj, ebx, 0, 0, (uint32_t)bs, 0, 0, 0);
        if (r == 0) {
            uint32_t W = bs[7] - bs[5];
            int32_t H = (int32_t)(bs[8] - bs[6]);
            uint32_t dpitch = FIELD(uint32_t, dstobj, 8);
            uint32_t spitch = FIELD(uint32_t, ebx, 8);
            uint32_t Dsrc = spitch - (bs[3] - bs[1]) * 4;
            uint32_t Ddst = dpitch - W * 4;
            uint32_t src = FIELD(uint32_t, ebx, 4) + bs[2] * spitch + bs[1] * 4;
            uint32_t dst = FIELD(uint32_t, dstobj, 4) + bs[6] * dpitch + bs[5] * 4;
            if (*(uint8_t *)&bs[0] != 0) {
                int32_t blocks = (int32_t)W >> 3;
                uint32_t rem = W & 7;
                uint32_t srcAdv = Dsrc + rem * 4;
                uint32_t dstAdv = Ddst + rem * 4;
                if (H > 0) {
                    int32_t h = H;
                    do {
                        if (blocks > 0) {
                            int32_t n = blocks;
                            do {
                                int k;
                                for (k = 0; k < 8; k++)
                                    CALL(Pixel16A_From32, dst + 4 * k, src + 4 * k);
                                dst += 0x20;
                                src += 0x20;
                                n--;
                            } while (n != 0);
                        }
                        if ((int32_t)rem > 0) {
                            uint32_t d = dst;
                            uint32_t s = src;
                            uint32_t n = rem;
                            do {
                                CALL(Pixel16A_From32, d, s);
                                d += 4;
                                s += 4;
                                n--;
                            } while (n != 0);
                        }
                        dst += dstAdv;
                        src += srcAdv;
                        h--;
                    } while (h != 0);
                }
            } else {
                uint32_t dstep = bs[16] * 4;
                uint32_t rowstep = spitch * bs[20];
                uint32_t xinit = bs[13];
                uint32_t xinc = bs[14];
                uint32_t xwrap = bs[15];
                uint32_t yinc = bs[18];
                uint32_t ywrap = bs[19];
                uint32_t yerr = bs[17];
                if (H > 0) {
                    int32_t h = H;
                    do {
                        uint32_t rowstart;
                        uint32_t xerr;
                        yerr += yinc;
                        if ((int32_t)yerr >= 0) {
                            src += spitch;
                            yerr -= ywrap;
                        }
                        rowstart = src;
                        xerr = xinit;
                        if ((int32_t)W > 0) {
                            uint32_t d = dst;
                            uint32_t n = W;
                            do {
                                xerr += xinc;
                                if ((int32_t)xerr >= 0) {
                                    src += 4;
                                    xerr -= xwrap;
                                }
                                CALL(Pixel16A_From32, d, src);
                                src += dstep;
                                d += 4;
                                n--;
                            } while (n != 0);
                        }
                        src = rowstart + rowstep;
                        dst += dpitch;
                        h--;
                    } while (h != 0);
                }
            }
        }
        break;
    }
    case 1:
        CALL(Blit_0x4ad0e0, (uint32_t)tmp, ebx, (uint32_t)tmp, (uint32_t)self + 0xc, (uint32_t)tmp, 0, 0, 0, 0, 0);
        break;
    case 2:
        CALL(Blit_0x4ba020, (uint32_t)tmp, ebx, (uint32_t)tmp, (uint32_t)self + 0xc, (uint32_t)tmp, 0, 0, 0, 0, 0);
        break;
    case 3:
        CALL(Blit_0x4ad580, (uint32_t)tmp, ebx, (uint32_t)tmp, (uint32_t)self + 0xc, (uint32_t)tmp, 0, 0, 0, 0, 0);
        break;
    default:
        break;
    }

    CALL(Surface_Unlock, (uint32_t)self);
    CALL(CanvasRef_Destruct, A);
    {
        uint32_t s = args[1];
        if (s != 0) {
            uint8_t c = *(uint8_t *)(s - 1);
            if (c == 0 || c == 0xff) {
                CALL(Mem_Free, s - 1);
            } else {
                *(uint8_t *)(s - 1) = (uint8_t)(c - 1);
            }
        }
    }
    return 0;
}
