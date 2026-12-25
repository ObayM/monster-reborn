#include "../decomp.h"

static uint32_t SumLowBytes16_562810(uint32_t a, uint32_t b, uint32_t c, uint32_t d)
{
    uint32_t s = 0;
    s += FIELD(uint32_t, (uint8_t *)a, 0x00) & 0xffu;
    s += FIELD(uint32_t, (uint8_t *)a, 0x04) & 0xffu;
    s += FIELD(uint32_t, (uint8_t *)a, 0x08) & 0xffu;
    s += FIELD(uint32_t, (uint8_t *)a, 0x0c) & 0xffu;
    s += FIELD(uint32_t, (uint8_t *)b, 0x00) & 0xffu;
    s += FIELD(uint32_t, (uint8_t *)b, 0x04) & 0xffu;
    s += FIELD(uint32_t, (uint8_t *)b, 0x08) & 0xffu;
    s += FIELD(uint32_t, (uint8_t *)b, 0x0c) & 0xffu;
    s += FIELD(uint32_t, (uint8_t *)c, 0x00) & 0xffu;
    s += FIELD(uint32_t, (uint8_t *)c, 0x04) & 0xffu;
    s += FIELD(uint32_t, (uint8_t *)c, 0x08) & 0xffu;
    s += FIELD(uint32_t, (uint8_t *)c, 0x0c) & 0xffu;
    s += FIELD(uint32_t, (uint8_t *)d, 0x00) & 0xffu;
    s += FIELD(uint32_t, (uint8_t *)d, 0x04) & 0xffu;
    s += FIELD(uint32_t, (uint8_t *)d, 0x08) & 0xffu;
    s += FIELD(uint32_t, (uint8_t *)d, 0x0c) & 0xffu;
    return s;
}

GAME_FN(0x562810, THISCALL, uint32_t, TextImage_DrawDown4x, (uint8_t *self))
{
    uint32_t local10, local14, local28, local2c;
    uint32_t var18, var1c, var20;
    uint32_t holder1[3], holder2[3], ctx[25];
    uint8_t *ctxp;
    uint32_t saved20, saved24, saved28, saved44, saved30, saved50, saved54;
    uint32_t h1v, h2v, objv, basev, stridev;
    uint32_t row0, row1, row2, row3, destv;
    uint32_t x, y, rv, tmpv, sumv;
    uint32_t srcpix, dstpix, alpha_s, alpha_d, qv, totalv, numv, resv;
    uint32_t *vt;
    int32_t s28, s2c;

    ctxp = (uint8_t *)ctx;

    CALL(Font_Measure, self + 0xc, &local10, &local14);
    if (local10 == 0 || local14 == 0) {
        local14 = 1;
        local10 = 1;
    }

    rv = CALL(Canvas_IsLoaded, (uint8_t *)FIELD(uint32_t, self, 8));
    if ((rv & 0xffu) == 0) {
        vt = (uint32_t *)FIELD(uint32_t, self, 0);
        if (CALL_THIS(vt[0x68 / 4], self, local14, local10, 0) != 0) {
            return 1;
        }
    } else {
        vt = (uint32_t *)FIELD(uint32_t, self, 0);
        CALL_THIS(vt[0x38 / 4], self, &local10, &local14);
    }

    saved24 = FIELD(uint32_t, self, 0x24);
    saved28 = FIELD(uint32_t, self, 0x28);
    CALL(Font_SetShadowColor, self + 0xc, 0xffffffffu);
    CALL(Font_SetColor, self + 0xc, 0x00ffffffu);
    saved20 = FIELD(uint32_t, self, 0x20);
    CALL(Font_SetQuality, self + 0xc, 4);
    saved30 = FIELD(uint32_t, self, 0x30);
    saved44 = FIELD(uint32_t, self, 0x44);
    CALL(Font_SetHeight, self + 0xc, saved30 * 4u);
    CALL(Font_SetLineHeight, self + 0xc, saved44 * 4u);

    CALL(CanvasRef_Construct, (uint8_t *)holder1);
    h1v = FIELD(uint32_t, (uint8_t *)holder1, 8);
    CALL(Canvas_SetUseDib, (uint8_t *)h1v, 1);

    CALL(Font_Measure, self + 0xc, &local28, &local2c);
    if (local28 == 0 || local2c == 0) {
        local2c = 1;
        local28 = 1;
    }

    if (CALL(Canvas_CreateCleared, (uint8_t *)h1v, local28, local2c) != 0) {
        CALL(CanvasRef_Destruct, (uint8_t *)holder1);
        return 2;
    }

    rv = CALL(Canvas_GetDC, (uint8_t *)h1v);
    CALL(Font_DrawText, self + 0xc, rv,
              FIELD(uint32_t, self, 0x58) * 4u,
              FIELD(uint32_t, self, 0x5c) * 4u);

    saved50 = FIELD(uint32_t, self, 0x50);
    saved54 = FIELD(uint32_t, self, 0x54);
    CALL(Font_SetOffset, self + 0xc, saved54, 0u - saved50);

    CALL(CanvasRef_Construct, (uint8_t *)holder2);
    h2v = FIELD(uint32_t, (uint8_t *)holder2, 8);
    CALL(Canvas_SetUseDib, (uint8_t *)h2v, 1);

    if (CALL(Canvas_CreateCleared, (uint8_t *)h2v, local10, local14) != 0) {
        CALL(CanvasRef_Destruct, (uint8_t *)holder2);
        CALL(CanvasRef_Destruct, (uint8_t *)holder1);
        return 2;
    }

    s28 = (int32_t)(((uint32_t)local28 >> 2) |
                    ((local28 & 0x80000000u) ? 0xc0000000u : 0u));
    s2c = (int32_t)(((uint32_t)local2c >> 2) |
                    ((local2c & 0x80000000u) ? 0xc0000000u : 0u));
    local28 = (uint32_t)s28;
    local2c = (uint32_t)s2c;
    if (s28 < (int32_t)local10) {
        local10 = (uint32_t)s28;
    }
    if (s2c < (int32_t)local14) {
        local14 = (uint32_t)s2c;
    }

    tmpv = (saved24 >> 16) & 0xffu;
    tmpv += (saved24 & 0xffu) << 16;
    tmpv += saved24 & 0xff00u;
    var20 = tmpv;
    var18 = 0;

    if ((int32_t)local14 > 0) {
        y = 0;
        do {
            h2v = FIELD(uint32_t, (uint8_t *)holder2, 8);
            objv = CALL(Canvas_GetBounds, (uint8_t *)h2v);
            basev = CALL(Canvas_GetPixels, (uint8_t *)h2v);
            stridev = FIELD(uint32_t, (uint8_t *)objv, 8);
            destv = basev + ((stridev * y) * 4u);

            h1v = FIELD(uint32_t, (uint8_t *)holder1, 8);
            objv = CALL(Canvas_GetBounds, (uint8_t *)h1v);
            basev = CALL(Canvas_GetPixels, (uint8_t *)h1v);
            stridev = FIELD(uint32_t, (uint8_t *)objv, 8);
            row0 = basev + ((stridev * y) << 4);

            objv = CALL(Canvas_GetBounds, (uint8_t *)h1v);
            row1 = row0 + FIELD(uint32_t, (uint8_t *)objv, 8) * 4u;

            objv = CALL(Canvas_GetBounds, (uint8_t *)h1v);
            row2 = row1 + FIELD(uint32_t, (uint8_t *)objv, 8) * 4u;

            objv = CALL(Canvas_GetBounds, (uint8_t *)h1v);
            row3 = row2 + FIELD(uint32_t, (uint8_t *)objv, 8) * 4u;

            if ((int32_t)local10 > 0) {
                x = 0;
                do {
                    sumv = SumLowBytes16_562810(row3, row2, row1, row0);
                    tmpv = ((sumv & 0xff0u) << 20) + var20;
                    FIELD(uint32_t, (uint8_t *)destv, 0) = tmpv;
                    destv += 4u;
                    row0 += 16u;
                    row1 += 16u;
                    row2 += 16u;
                    row3 += 16u;
                    x++;
                } while ((int32_t)x < (int32_t)local10);
            }

            y++;
            var18 = y;
        } while ((int32_t)y < (int32_t)local14);
    }

    CALL(Font_SetHeight, self + 0xc, saved30);
    CALL(Font_SetLineHeight, self + 0xc, saved44);

    if (saved28 != 0xffffffffu) {
        CALL(TextImage_Init, ctxp);
        CALL(String_AssignSub, ctxp + 0x10, self + 0x10, 0,
                  String_NoPosition);

        FIELD(uint32_t, ctxp, 0x20) = FIELD(uint32_t, self, 0x20);
        FIELD(uint32_t, ctxp, 0x28) = FIELD(uint32_t, self, 0x28);
        FIELD(uint32_t, ctxp, 0x24) = FIELD(uint32_t, self, 0x24);
        FIELD(uint32_t, ctxp, 0x2c) = FIELD(uint32_t, self, 0x2c);
        FIELD(uint32_t, ctxp, 0x30) = FIELD(uint32_t, self, 0x30);

        CALL(String_AssignSub, ctxp + 0x34, self + 0x34, 0,
                  String_NoPosition);

        FIELD(uint32_t, ctxp, 0x44) = FIELD(uint32_t, self, 0x44);
        FIELD(uint32_t, ctxp, 0x48) = FIELD(uint32_t, self, 0x48);
        FIELD(uint8_t, ctxp, 0x4d) = FIELD(uint8_t, self, 0x4d);
        FIELD(uint8_t, ctxp, 0x4c) = FIELD(uint8_t, self, 0x4c);
        FIELD(uint32_t, ctxp, 0x54) = FIELD(uint32_t, self, 0x54);
        FIELD(uint8_t, ctxp, 0x4e) = FIELD(uint8_t, self, 0x4e);
        FIELD(uint32_t, ctxp, 0x50) = FIELD(uint32_t, self, 0x50);

        CALL(Font_SetColor, ctxp + 0xc, saved28);
        CALL(Font_SetShadowColor, ctxp + 0xc, 0xffffffffu);

        FIELD(uint32_t, ctxp, 0x58) = FIELD(uint32_t, ctxp, 0x50);
        FIELD(uint32_t, ctxp, 0x5c) = FIELD(uint32_t, ctxp, 0x54);

        CALL(TextImage_Draw4x, ctxp);

        var20 = 0;
        if ((int32_t)local14 > 0) {
            y = 0;
            do {
                h2v = FIELD(uint32_t, (uint8_t *)holder2, 8);
                objv = CALL(Canvas_GetBounds, (uint8_t *)h2v);
                basev = CALL(Canvas_GetPixels, (uint8_t *)h2v);
                stridev = FIELD(uint32_t, (uint8_t *)objv, 8);
                var18 = basev + ((stridev * y) * 4u);

                tmpv = FIELD(uint32_t, ctxp, 8);
                objv = CALL(Canvas_GetBounds, (uint8_t *)tmpv);
                basev = CALL(Canvas_GetPixels, (uint8_t *)tmpv);
                stridev = FIELD(uint32_t, (uint8_t *)objv, 8);
                var1c = basev + ((stridev * y) * 4u);

                if ((int32_t)local10 > 0) {
                    x = 0;
                    do {
                        srcpix = FIELD(uint32_t, (uint8_t *)var18, 0);
                        dstpix = FIELD(uint32_t, (uint8_t *)var1c, 0);
                        alpha_s = srcpix >> 24;
                        alpha_d = dstpix >> 24;
                        qv = (alpha_d * (0xffu - alpha_s)) / 0xffu;
                        totalv = qv + alpha_s;

                        if (totalv != 0) {
                            if (qv == 0) {
                                FIELD(uint32_t, (uint8_t *)var1c, 0) = srcpix;
                            } else {
                                numv = ((dstpix & 0xff0000u) * qv) +
                                       ((srcpix & 0xff0000u) * alpha_s);
                                resv = (numv / totalv) & 0xff0000u;

                                numv = ((dstpix & 0xff00u) * qv) +
                                       ((srcpix & 0xff00u) * alpha_s);
                                resv += (numv / totalv) & 0xff00u;

                                numv = ((dstpix & 0xffu) * qv) +
                                       ((srcpix & 0xffu) * alpha_s);
                                resv += numv / totalv;
                                resv += totalv << 24;

                                FIELD(uint32_t, (uint8_t *)var18, 0) = resv;
                            }
                        }

                        var18 += 4u;
                        var1c += 4u;
                        x++;
                    } while ((int32_t)x < (int32_t)local10);
                }

                y++;
                var20 = y;
            } while ((int32_t)y < (int32_t)local14);
        }

        FIELD(uint32_t, ctxp, 0) = ADDR(TextImage_Vtable);
        CALL(Font_Destruct, ctxp + 0xc);
        CALL(CanvasRef_Destruct, ctxp);
    }

    CALL(Font_SetQuality, self + 0xc, saved20);
    CALL(Font_SetColor, self + 0xc, saved24);
    CALL(Font_SetShadowColor, self + 0xc, saved28);

    vt = (uint32_t *)FIELD(uint32_t, self, 0);
    CALL_THIS(vt[0x38 / 4], self, &var20, &var18);

    if ((int32_t)local14 > 0) {
        y = 0;
        do {
            basev = CALL(Canvas_GetPixels, (uint8_t *)FIELD(uint32_t, self, 8));
            destv = basev + ((var20 - y) * 4u) - 4u;

            h2v = FIELD(uint32_t, (uint8_t *)holder2, 8);
            objv = CALL(Canvas_GetBounds, (uint8_t *)h2v);
            basev = CALL(Canvas_GetPixels, (uint8_t *)h2v);
            stridev = FIELD(uint32_t, (uint8_t *)objv, 8);
            tmpv = basev + ((stridev * y) * 4u);

            if ((int32_t)local10 > 0) {
                x = 0;
                do {
                    rv = FIELD(uint32_t, (uint8_t *)tmpv, 0);
                    tmpv += 4u;
                    FIELD(uint32_t, (uint8_t *)destv, 0) = rv;
                    destv += var20 * 4u;
                    x++;
                } while ((int32_t)x < (int32_t)local10);
            }

            y++;
        } while ((int32_t)y < (int32_t)local14);
    }

    CALL(Font_SetOffset, self + 0xc, saved50, saved54);

    tmpv = FIELD(uint32_t, self, 8);
    vt = (uint32_t *)FIELD(uint32_t, (uint8_t *)tmpv, 0);
    rv = CALL_THIS(vt[0x90 / 4], (uint8_t *)tmpv);
    FIELD(uint8_t, (uint8_t *)rv, 0) = 1;

    CALL(CanvasRef_Destruct, (uint8_t *)holder2);
    CALL(CanvasRef_Destruct, (uint8_t *)holder1);
    return 0;
}
