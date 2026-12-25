#include "../decomp.h"

GAME_FN(0x561530, THISCALL, uint32_t, TextImage_DrawAcross2x, (uint8_t *self)) {
    int32_t v10, v14;
    int32_t v24, v2c;
    uint32_t saved20, saved24, saved28, saved30, saved44;
    uint32_t holder[3];
    uint32_t obj_words[0x19];
    uint8_t *obj = (uint8_t *)obj_words;
    uint32_t vtable;
    uint32_t flag;
    uint32_t res;
    uint32_t obj8;

    CALL(Font_Measure, self + 0xc, &v10, &v14);
    if (v10 == 0 || v14 == 0) {
        v14 = 1;
        v10 = 1;
    }

    obj8 = FIELD(uint32_t, self, 0x8);
    flag = CALL(Canvas_IsLoaded, obj8) & 0xffu;
    vtable = FIELD(uint32_t, self, 0x0);
    if (flag == 0) {
        if (CALL_THIS(*(uint32_t *)(vtable + 0x68), self, v10, v14, 0) != 0)
            return 1;
    } else {
        CALL_THIS(*(uint32_t *)(vtable + 0x38), self, &v10, &v14);
    }

    saved24 = FIELD(uint32_t, self, 0x24);
    saved28 = FIELD(uint32_t, self, 0x28);
    CALL(Font_SetShadowColor, self + 0xc, 0xffffffffu);
    CALL(Font_SetColor, self + 0xc, 0x00ffffffu);
    saved20 = FIELD(uint32_t, self, 0x20);
    CALL(Font_SetQuality, self + 0xc, 4);
    saved30 = FIELD(uint32_t, self, 0x30);
    saved44 = FIELD(uint32_t, self, 0x44);
    CALL(Font_SetHeight, self + 0xc, saved30 + saved30);
    CALL(Font_SetLineHeight, self + 0xc, saved44 + saved44);

    CALL(CanvasRef_Construct, holder);
    CALL(Canvas_SetUseDib, holder[2], 1);

    CALL(Font_Measure, self + 0xc, &v24, &v2c);
    if (v24 == 0 || v2c == 0) {
        v2c = 1;
        v24 = 1;
    }
    res = CALL(Canvas_CreateCleared, holder[2], v24, v2c);
    if (res != 0) {
        CALL(CanvasRef_Destruct, holder);
        return 2;
    }

    res = CALL(Canvas_GetDC, holder[2]);
    {
        uint32_t a5c = FIELD(uint32_t, self, 0x5c);
        uint32_t a58 = FIELD(uint32_t, self, 0x58);
        CALL(Font_DrawText, self + 0xc, res, a58 + a58, a5c + a5c);
    }

    {
        uint32_t u;
        u = (uint32_t)v24;
        v24 = (int32_t)((u >> 1) | (u & 0x80000000u));
        u = (uint32_t)v2c;
        v2c = (int32_t)((u >> 1) | (u & 0x80000000u));
    }
    if (v24 < v10)
        v10 = v24;
    if (v2c < v14)
        v14 = v2c;

    {
        uint32_t baseColor = ((saved24 >> 16) & 0xffu)
                           + ((saved24 & 0xffu) << 16)
                           + (saved24 & 0xff00u);

        if (v14 > 0) {
            int32_t row;
            for (row = 0; row < v14; ++row) {
                uint32_t ob8 = FIELD(uint32_t, self, 0x8);
                uint32_t desc1 = CALL(Canvas_GetBounds, ob8);
                uint32_t base1 = CALL(Canvas_GetPixels, ob8);
                uint32_t stride1 = FIELD(uint32_t, (uint8_t *)desc1, 0x8);
                uint32_t h2 = holder[2];
                uint32_t p1 = base1 + stride1 * (uint32_t)row * 4u;
                uint32_t desc2 = CALL(Canvas_GetBounds, h2);
                uint32_t base2 = CALL(Canvas_GetPixels, h2);
                uint32_t stride2 = FIELD(uint32_t, (uint8_t *)desc2, 0x8);
                uint32_t h2b = holder[2];
                uint32_t p2 = base2 + stride2 * (uint32_t)row * 8u;
                uint32_t desc3 = CALL(Canvas_GetBounds, h2b);
                uint32_t extra = FIELD(uint32_t, (uint8_t *)desc3, 0x8);
                uint32_t p3 = p2 + extra * 4u;
                int32_t col;

                for (col = 0; col < v10; ++col) {
                    uint32_t sum;
                    sum = *(uint32_t *)(p3 + 4) & 0xffu;
                    sum += *(uint32_t *)(p2 + 4) & 0xffu;
                    sum += *(uint32_t *)(p3) & 0xffu;
                    sum += *(uint32_t *)(p2) & 0xffu;
                    *(uint32_t *)p1 = ((sum & 0x3fcu) << 22) + baseColor;
                    p1 += 4;
                    p2 += 8;
                    p3 += 8;
                }
            }
        }
    }

    CALL(Font_SetHeight, self + 0xc, saved30);
    CALL(Font_SetLineHeight, self + 0xc, saved44);

    if (saved28 != 0xffffffffu) {
        uint32_t t20, t24, t28, t2c, t30, g;
        uint32_t t44, t48, t50, t54;
        uint8_t b4c, b4d, b4e;

        CALL(TextImage_Init, obj);

        g = String_NoPosition;
        CALL(String_AssignSub, obj + 0x10, self + 0x10, 0, g);

        t20 = FIELD(uint32_t, self, 0x20);
        t28 = FIELD(uint32_t, self, 0x28);
        t24 = FIELD(uint32_t, self, 0x24);
        FIELD(uint32_t, obj, 0x20) = t20;
        t2c = FIELD(uint32_t, self, 0x2c);
        FIELD(uint32_t, obj, 0x28) = t28;
        g = String_NoPosition;
        FIELD(uint32_t, obj, 0x2c) = t2c;
        FIELD(uint32_t, obj, 0x24) = t24;
        t30 = FIELD(uint32_t, self, 0x30);
        FIELD(uint32_t, obj, 0x30) = t30;
        CALL(String_AssignSub, obj + 0x34, self + 0x34, 0, g);

        t44 = FIELD(uint32_t, self, 0x44);
        t48 = FIELD(uint32_t, self, 0x48);
        b4c = FIELD(uint8_t, self, 0x4c);
        FIELD(uint32_t, obj, 0x44) = t44;
        b4d = FIELD(uint8_t, self, 0x4d);
        FIELD(uint32_t, obj, 0x48) = t48;
        b4e = FIELD(uint8_t, self, 0x4e);
        FIELD(uint8_t, obj, 0x4c) = b4c;
        t50 = FIELD(uint32_t, self, 0x50);
        FIELD(uint8_t, obj, 0x4d) = b4d;
        t54 = FIELD(uint32_t, self, 0x54);
        FIELD(uint8_t, obj, 0x4e) = b4e;
        FIELD(uint32_t, obj, 0x50) = t50;
        FIELD(uint32_t, obj, 0x54) = t54;

        CALL(Font_SetColor, obj + 0x0c, saved28);
        CALL(Font_SetShadowColor, obj + 0x0c, 0xffffffffu);

        t50 = FIELD(uint32_t, obj, 0x50);
        t54 = FIELD(uint32_t, obj, 0x54);
        FIELD(uint32_t, obj, 0x58) = t50;
        FIELD(uint32_t, obj, 0x5c) = t54;

        CALL(TextImage_Draw2x, obj);

        if (v14 > 0) {
            int32_t row;
            for (row = 0; row < v14; ++row) {
                uint32_t ob8 = FIELD(uint32_t, self, 0x8);
                uint32_t descA = CALL(Canvas_GetBounds, ob8);
                uint32_t baseA = CALL(Canvas_GetPixels, ob8);
                uint32_t strideA = FIELD(uint32_t, (uint8_t *)descA, 0x8);
                uint32_t pA = baseA + strideA * (uint32_t)row * 4u;
                uint32_t localObj = FIELD(uint32_t, obj, 0x8);
                uint32_t descB = CALL(Canvas_GetBounds, localObj);
                uint32_t baseB = CALL(Canvas_GetPixels, localObj);
                uint32_t strideB = FIELD(uint32_t, (uint8_t *)descB, 0x8);
                uint32_t pB = baseB + strideB * (uint32_t)row * 4u;
                int32_t col;

                for (col = 0; col < v10; ++col) {
                    uint32_t A = *(uint32_t *)pA;
                    uint32_t B = *(uint32_t *)pB;
                    uint32_t alphaA = A >> 24;
                    uint32_t alphaB = B >> 24;
                    uint32_t iv5 = (alphaB * (255u - alphaA)) / 255u;
                    uint32_t denom = iv5 + alphaA;

                    if (denom != 0) {
                        if (iv5 == 0) {
                            *(uint32_t *)pB = A;
                        } else {
                            uint32_t num;
                            uint32_t out = 0;
                            num = ((B & 0xff0000u) * iv5) + ((A & 0xff0000u) * alphaA);
                            out += (num / denom) & 0xff0000u;
                            num = ((B & 0xff00u) * iv5) + ((A & 0xff00u) * alphaA);
                            out += (num / denom) & 0xff00u;
                            num = ((B & 0xffu) * iv5) + ((A & 0xffu) * alphaA);
                            out += num / denom;
                            out += denom << 24;
                            *(uint32_t *)pA = out;
                        }
                    }
                    pA += 4;
                    pB += 4;
                }
            }
        }

        FIELD(uint32_t, obj, 0x0) = ADDR(TextImage_Vtable);
        CALL(Font_Destruct, obj + 0x0c);
        CALL(CanvasRef_Destruct, obj);
    }

    CALL(Font_SetQuality, self + 0xc, saved20);
    CALL(Font_SetColor, self + 0xc, saved24);
    CALL(Font_SetShadowColor, self + 0xc, saved28);

    obj8 = FIELD(uint32_t, self, 0x8);
    {
        uint32_t vt8 = FIELD(uint32_t, (uint8_t *)obj8, 0x0);
        uint32_t rptr = CALL_THIS(*(uint32_t *)(vt8 + 0x90), obj8);
        FIELD(uint8_t, (uint8_t *)rptr, 0x0) = 1;
    }
    CALL(CanvasRef_Destruct, holder);
    return 0;
}
