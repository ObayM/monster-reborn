#include "../decomp.h"

GAME_FN(0x562140, THISCALL, uint32_t, TextImage_DrawDown2x, (uint8_t *self))
{
    uint32_t v10, v14, v1c, v24, v28, v2c;
    uint32_t o20, o24, o28, o30, o44, o50, o54;
    uint32_t obj1[3];
    uint32_t obj2[3];
    uint32_t local60w[0x19];
    uint8_t *local60 = (uint8_t *)local60w;
    uint32_t selfp = (uint32_t)self;
    uint32_t subp = selfp + 12u;
    uint32_t vt, t;

    CALL(Font_Measure, subp, (uint32_t)&v10, (uint32_t)&v14);
    if (v10 == 0u || v14 == 0u) {
        v14 = 1u;
        v10 = 1u;
    }

    t = CALL(Canvas_IsLoaded, FIELD(uint32_t, self, 0x08));
    vt = FIELD(uint32_t, self, 0x00);
    if ((t & 0xffu) == 0u) {
        if (CALL_THIS(FIELD(uint32_t, (void *)vt, 0x68), selfp, v14, v10, 0u) != 0u)
            return 1u;
    } else {
        CALL_THIS(FIELD(uint32_t, (void *)vt, 0x38), selfp, (uint32_t)&v10, (uint32_t)&v14);
    }

    o24 = FIELD(uint32_t, self, 0x24);
    o28 = FIELD(uint32_t, self, 0x28);
    CALL(Font_SetShadowColor, subp, 0xffffffffu);
    CALL(Font_SetColor, subp, 0x00ffffffu);
    o20 = FIELD(uint32_t, self, 0x20);
    CALL(Font_SetQuality, subp, 4u);
    o30 = FIELD(uint32_t, self, 0x30);
    o44 = FIELD(uint32_t, self, 0x44);
    CALL(Font_SetHeight, subp, o30 * 2u);
    CALL(Font_SetLineHeight, subp, o44 * 2u);

    CALL(CanvasRef_Construct, (uint32_t)obj1);
    CALL(Canvas_SetUseDib, FIELD(uint32_t, obj1, 0x08), 1u);
    CALL(Font_Measure, subp, (uint32_t)&v28, (uint32_t)&v2c);
    if (v28 == 0u || v2c == 0u) {
        v2c = 1u;
        v28 = 1u;
    }
    if (CALL(Canvas_CreateCleared, FIELD(uint32_t, obj1, 0x08), v28, v2c) != 0u) {
        CALL(CanvasRef_Destruct, (uint32_t)obj1);
        return 2u;
    }

    t = CALL(Canvas_GetDC, FIELD(uint32_t, obj1, 0x08));
    CALL(Font_DrawText, subp, t,
              FIELD(uint32_t, self, 0x58) * 2u,
              FIELD(uint32_t, self, 0x5c) * 2u);

    o50 = FIELD(uint32_t, self, 0x50);
    o54 = FIELD(uint32_t, self, 0x54);
    CALL(Font_SetOffset, subp, o54, 0u - o50);

    CALL(CanvasRef_Construct, (uint32_t)obj2);
    CALL(Canvas_SetUseDib, FIELD(uint32_t, obj2, 0x08), 1u);
    if (CALL(Canvas_CreateCleared, FIELD(uint32_t, obj2, 0x08), v10, v14) != 0u) {
        CALL(CanvasRef_Destruct, (uint32_t)obj2);
        CALL(CanvasRef_Destruct, (uint32_t)obj1);
        return 2u;
    }

    v28 = (uint32_t)((int32_t)v28 >> 1);
    v2c = (uint32_t)((int32_t)v2c >> 1);
    if ((int32_t)v28 < (int32_t)v10)
        v10 = v28;
    if ((int32_t)v2c < (int32_t)v14)
        v14 = v2c;

    {
        uint32_t base_color =
            ((o24 >> 16) & 0xffu) + ((o24 & 0xffu) << 16) + (o24 & 0xff00u);
        int32_t row = 0;

        while ((int32_t)v14 > 0 && row < (int32_t)v14) {
            uint32_t ts2 = CALL(Canvas_GetBounds, FIELD(uint32_t, obj2, 0x08));
            uint32_t bs2 = CALL(Canvas_GetPixels, FIELD(uint32_t, obj2, 0x08));
            uint32_t outptr =
                bs2 + FIELD(uint32_t, (void *)ts2, 0x08) * (uint32_t)row * 4u;

            uint32_t t1 = CALL(Canvas_GetBounds, FIELD(uint32_t, obj1, 0x08));
            uint32_t b1 = CALL(Canvas_GetPixels, FIELD(uint32_t, obj1, 0x08));
            uint32_t ptr_s =
                b1 + FIELD(uint32_t, (void *)t1, 0x08) * (uint32_t)row * 8u;

            uint32_t t2 = CALL(Canvas_GetBounds, FIELD(uint32_t, obj1, 0x08));
            uint32_t ptr_c =
                ptr_s + FIELD(uint32_t, (void *)t2, 0x08) * 4u;

            if ((int32_t)v10 > 0) {
                int32_t col = 0;
                while (col < (int32_t)v10) {
                    uint32_t sum = 0u;
                    sum += *(uint32_t *)(ptr_c + 4u) & 0xffu;
                    sum += *(uint32_t *)(ptr_s + 4u) & 0xffu;
                    sum += *(uint32_t *)(ptr_c) & 0xffu;
                    sum += *(uint32_t *)(ptr_s) & 0xffu;
                    *(uint32_t *)outptr =
                        ((sum & 0x3fcu) << 22) + base_color;
                    ptr_c += 8u;
                    ptr_s += 8u;
                    outptr += 4u;
                    col++;
                }
            }
            row++;
        }
    }

    CALL(Font_SetHeight, subp, o30);
    CALL(Font_SetLineHeight, subp, o44);

    if (o28 != 0xffffffffu) {
        CALL(TextImage_Init, (uint32_t)local60);
        CALL(String_AssignSub, (uint32_t)(local60 + 0x10), selfp + 0x10u, 0u,
                  String_NoPosition);

        FIELD(uint32_t, local60, 0x20) = FIELD(uint32_t, self, 0x20);
        FIELD(uint32_t, local60, 0x24) = FIELD(uint32_t, self, 0x24);
        FIELD(uint32_t, local60, 0x28) = FIELD(uint32_t, self, 0x28);
        FIELD(uint32_t, local60, 0x2c) = FIELD(uint32_t, self, 0x2c);
        FIELD(uint32_t, local60, 0x30) = FIELD(uint32_t, self, 0x30);

        CALL(String_AssignSub, (uint32_t)(local60 + 0x34), selfp + 0x34u, 0u,
                  String_NoPosition);

        FIELD(uint32_t, local60, 0x44) = FIELD(uint32_t, self, 0x44);
        FIELD(uint32_t, local60, 0x48) = FIELD(uint32_t, self, 0x48);
        FIELD(uint8_t,  local60, 0x4c) = FIELD(uint8_t,  self, 0x4c);
        FIELD(uint8_t,  local60, 0x4d) = FIELD(uint8_t,  self, 0x4d);
        FIELD(uint32_t, local60, 0x50) = FIELD(uint32_t, self, 0x50);
        FIELD(uint8_t,  local60, 0x4e) = FIELD(uint8_t,  self, 0x4e);
        FIELD(uint32_t, local60, 0x54) = FIELD(uint32_t, self, 0x54);

        CALL(Font_SetColor, (uint32_t)(local60 + 0x0c), o28);
        CALL(Font_SetShadowColor, (uint32_t)(local60 + 0x0c), 0xffffffffu);

        FIELD(uint32_t, local60, 0x5c) = FIELD(uint32_t, local60, 0x54);
        FIELD(uint32_t, local60, 0x58) = FIELD(uint32_t, local60, 0x50);

        CALL(TextImage_Draw2x, (uint32_t)local60);

        {
            int32_t row = 0;
            while ((int32_t)v14 > 0 && row < (int32_t)v14) {
                uint32_t p2 = FIELD(uint32_t, obj2, 0x08);
                uint32_t ta = CALL(Canvas_GetBounds, p2);
                uint32_t ba = CALL(Canvas_GetPixels, p2);
                uint32_t ptrA =
                    ba + FIELD(uint32_t, (void *)ta, 0x08) * (uint32_t)row * 4u;

                uint32_t pb = FIELD(uint32_t, local60, 0x08);
                uint32_t tb = CALL(Canvas_GetBounds, pb);
                uint32_t bb = CALL(Canvas_GetPixels, pb);
                uint32_t ptrB =
                    bb + FIELD(uint32_t, (void *)tb, 0x08) * (uint32_t)row * 4u;

                if ((int32_t)v10 > 0) {
                    int32_t col = 0;
                    while (col < (int32_t)v10) {
                        uint32_t colorA = *(uint32_t *)ptrA;
                        uint32_t colorB = *(uint32_t *)ptrB;
                        uint32_t alphaA = colorA >> 24;
                        uint32_t alphaB = colorB >> 24;

                        int32_t q =
                            ((int32_t)alphaB * (int32_t)(0xffu - alphaA)) / 255;
                        uint32_t sum = (uint32_t)q + alphaA;

                        if (sum != 0u) {
                            if (q == 0) {
                                *(uint32_t *)ptrB = colorA;
                            } else {
                                uint32_t red_n =
                                    ((colorB & 0xff0000u) * (uint32_t)q) +
                                    ((colorA & 0xff0000u) * alphaA);
                                uint32_t red = (red_n / sum) & 0xff0000u;

                                uint32_t green_n =
                                    ((colorB & 0xff00u) * (uint32_t)q) +
                                    ((colorA & 0xff00u) * alphaA);
                                uint32_t green = (green_n / sum) & 0xff00u;

                                uint32_t blue_n =
                                    ((colorB & 0xffu) * (uint32_t)q) +
                                    ((colorA & 0xffu) * alphaA);
                                uint32_t blue = blue_n / sum;

                                *(uint32_t *)ptrA =
                                    red + green + blue + (sum << 24);
                            }
                        }

                        ptrA += 4u;
                        ptrB += 4u;
                        col++;
                    }
                }
                row++;
            }
        }

        FIELD(uint32_t, local60, 0x00) = ADDR(TextImage_Vtable);
        CALL(Font_Destruct, (uint32_t)(local60 + 0x0c));
        CALL(CanvasRef_Destruct, (uint32_t)local60);
    }

    CALL(Font_SetQuality, subp, o20);
    CALL(Font_SetColor, subp, o24);
    CALL(Font_SetShadowColor, subp, o28);

    vt = FIELD(uint32_t, self, 0x00);
    CALL_THIS(FIELD(uint32_t, (void *)vt, 0x38), selfp,
              (uint32_t)&v1c, (uint32_t)&v24);

    {
        int32_t row = 0;
        while ((int32_t)v14 > 0 && row < (int32_t)v14) {
            uint32_t dest_obj = FIELD(uint32_t, self, 0x08);
            uint32_t dest_base = CALL(Canvas_GetPixels, dest_obj);
            uint32_t dest_off = v1c - (uint32_t)row;
            uint32_t destp = dest_base + dest_off * 4u - 4u;

            uint32_t src_obj = FIELD(uint32_t, obj2, 0x08);
            uint32_t tsrc = CALL(Canvas_GetBounds, src_obj);
            uint32_t src_base = CALL(Canvas_GetPixels, src_obj);
            uint32_t srcp =
                src_base + FIELD(uint32_t, (void *)tsrc, 0x08) * (uint32_t)row * 4u;

            if ((int32_t)v10 > 0) {
                int32_t col = 0;
                while (col < (int32_t)v10) {
                    uint32_t val = *(uint32_t *)srcp;
                    srcp += 4u;
                    *(uint32_t *)destp = val;
                    destp += v1c * 4u;
                    col++;
                }
            }
            row++;
        }
    }

    CALL(Font_SetOffset, subp, o50, o54);

    {
        uint32_t obj8 = FIELD(uint32_t, self, 0x08);
        uint32_t vt8 = FIELD(uint32_t, (void *)obj8, 0x00);
        uint32_t ret = CALL_THIS(FIELD(uint32_t, (void *)vt8, 0x90), obj8);
        *(uint8_t *)ret = 1;
    }

    CALL(CanvasRef_Destruct, (uint32_t)obj2);
    CALL(CanvasRef_Destruct, (uint32_t)obj1);
    return 0u;
}
