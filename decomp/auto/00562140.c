#include "../decomp.h"

/* combines two temporary rendered surfaces and copies the result back into the object's surface */
GAME_FN(0x562140, THISCALL, uint32_t, sub_562140, (uint8_t *self))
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

    CALL_THIS(0x545350, subp, (uint32_t)&v10, (uint32_t)&v14);
    if (v10 == 0u || v14 == 0u) {
        v14 = 1u;
        v10 = 1u;
    }

    t = CALL_THIS(0x4975d0, FIELD(uint32_t, self, 0x08));
    vt = FIELD(uint32_t, self, 0x00);
    if ((t & 0xffu) == 0u) {
        if (CALL_THIS(FIELD(uint32_t, (void *)vt, 0x68), selfp, v14, v10, 0u) != 0u)
            return 1u;
    } else {
        CALL_THIS(FIELD(uint32_t, (void *)vt, 0x38), selfp, (uint32_t)&v10, (uint32_t)&v14);
    }

    o24 = FIELD(uint32_t, self, 0x24);
    o28 = FIELD(uint32_t, self, 0x28);
    CALL_THIS(0x544b40, subp, 0xffffffffu);
    CALL_THIS(0x544b30, subp, 0x00ffffffu);
    o20 = FIELD(uint32_t, self, 0x20);
    CALL_THIS(0x544ac0, subp, 4u);
    o30 = FIELD(uint32_t, self, 0x30);
    o44 = FIELD(uint32_t, self, 0x44);
    CALL_THIS(0x544b20, subp, o30 * 2u);
    CALL_THIS(0x544b60, subp, o44 * 2u);

    CALL_THIS(0x496760, (uint32_t)obj1);
    CALL_THIS(0x496c80, FIELD(uint32_t, obj1, 0x08), 1u);
    CALL_THIS(0x545350, subp, (uint32_t)&v28, (uint32_t)&v2c);
    if (v28 == 0u || v2c == 0u) {
        v2c = 1u;
        v28 = 1u;
    }
    if (CALL_THIS(0x496a80, FIELD(uint32_t, obj1, 0x08), v28, v2c) != 0u) {
        CALL_THIS(0x4969f0, (uint32_t)obj1);
        return 2u;
    }

    t = CALL_THIS(0x496c90, FIELD(uint32_t, obj1, 0x08));
    CALL_THIS(0x545200, subp, t,
              FIELD(uint32_t, self, 0x58) * 2u,
              FIELD(uint32_t, self, 0x5c) * 2u);

    o50 = FIELD(uint32_t, self, 0x50);
    o54 = FIELD(uint32_t, self, 0x54);
    CALL_THIS(0x5451e0, subp, o54, 0u - o50);

    CALL_THIS(0x496760, (uint32_t)obj2);
    CALL_THIS(0x496c80, FIELD(uint32_t, obj2, 0x08), 1u);
    if (CALL_THIS(0x496a80, FIELD(uint32_t, obj2, 0x08), v10, v14) != 0u) {
        CALL_THIS(0x4969f0, (uint32_t)obj2);
        CALL_THIS(0x4969f0, (uint32_t)obj1);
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
            uint32_t ts2 = CALL_THIS(0x496c00, FIELD(uint32_t, obj2, 0x08));
            uint32_t bs2 = CALL_THIS(0x497810, FIELD(uint32_t, obj2, 0x08));
            uint32_t outptr =
                bs2 + FIELD(uint32_t, (void *)ts2, 0x08) * (uint32_t)row * 4u;

            uint32_t t1 = CALL_THIS(0x496c00, FIELD(uint32_t, obj1, 0x08));
            uint32_t b1 = CALL_THIS(0x497810, FIELD(uint32_t, obj1, 0x08));
            uint32_t ptr_s =
                b1 + FIELD(uint32_t, (void *)t1, 0x08) * (uint32_t)row * 8u;

            uint32_t t2 = CALL_THIS(0x496c00, FIELD(uint32_t, obj1, 0x08));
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

    CALL_THIS(0x544b20, subp, o30);
    CALL_THIS(0x544b60, subp, o44);

    if (o28 != 0xffffffffu) {
        CALL_THIS(0x560e50, (uint32_t)local60);
        CALL_THIS(0x403f40, (uint32_t)(local60 + 0x10), selfp + 0x10u, 0u,
                  GAME_VAR(uint32_t, 0x5da354));

        FIELD(uint32_t, local60, 0x20) = FIELD(uint32_t, self, 0x20);
        FIELD(uint32_t, local60, 0x24) = FIELD(uint32_t, self, 0x24);
        FIELD(uint32_t, local60, 0x28) = FIELD(uint32_t, self, 0x28);
        FIELD(uint32_t, local60, 0x2c) = FIELD(uint32_t, self, 0x2c);
        FIELD(uint32_t, local60, 0x30) = FIELD(uint32_t, self, 0x30);

        CALL_THIS(0x403f40, (uint32_t)(local60 + 0x34), selfp + 0x34u, 0u,
                  GAME_VAR(uint32_t, 0x5da354));

        FIELD(uint32_t, local60, 0x44) = FIELD(uint32_t, self, 0x44);
        FIELD(uint32_t, local60, 0x48) = FIELD(uint32_t, self, 0x48);
        FIELD(uint8_t,  local60, 0x4c) = FIELD(uint8_t,  self, 0x4c);
        FIELD(uint8_t,  local60, 0x4d) = FIELD(uint8_t,  self, 0x4d);
        FIELD(uint32_t, local60, 0x50) = FIELD(uint32_t, self, 0x50);
        FIELD(uint8_t,  local60, 0x4e) = FIELD(uint8_t,  self, 0x4e);
        FIELD(uint32_t, local60, 0x54) = FIELD(uint32_t, self, 0x54);

        CALL_THIS(0x544b30, (uint32_t)(local60 + 0x0c), o28);
        CALL_THIS(0x544b40, (uint32_t)(local60 + 0x0c), 0xffffffffu);

        FIELD(uint32_t, local60, 0x5c) = FIELD(uint32_t, local60, 0x54);
        FIELD(uint32_t, local60, 0x58) = FIELD(uint32_t, local60, 0x50);

        CALL_THIS(0x561250, (uint32_t)local60);

        {
            int32_t row = 0;
            while ((int32_t)v14 > 0 && row < (int32_t)v14) {
                uint32_t p2 = FIELD(uint32_t, obj2, 0x08);
                uint32_t ta = CALL_THIS(0x496c00, p2);
                uint32_t ba = CALL_THIS(0x497810, p2);
                uint32_t ptrA =
                    ba + FIELD(uint32_t, (void *)ta, 0x08) * (uint32_t)row * 4u;

                uint32_t pb = FIELD(uint32_t, local60, 0x08);
                uint32_t tb = CALL_THIS(0x496c00, pb);
                uint32_t bb = CALL_THIS(0x497810, pb);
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

        FIELD(uint32_t, local60, 0x00) = 0x005db48cu;
        CALL_THIS(0x544a40, (uint32_t)(local60 + 0x0c));
        CALL_THIS(0x4969f0, (uint32_t)local60);
    }

    CALL_THIS(0x544ac0, subp, o20);
    CALL_THIS(0x544b30, subp, o24);
    CALL_THIS(0x544b40, subp, o28);

    vt = FIELD(uint32_t, self, 0x00);
    CALL_THIS(FIELD(uint32_t, (void *)vt, 0x38), selfp,
              (uint32_t)&v1c, (uint32_t)&v24);

    {
        int32_t row = 0;
        while ((int32_t)v14 > 0 && row < (int32_t)v14) {
            uint32_t dest_obj = FIELD(uint32_t, self, 0x08);
            uint32_t dest_base = CALL_THIS(0x497810, dest_obj);
            uint32_t dest_off = v1c - (uint32_t)row;
            uint32_t destp = dest_base + dest_off * 4u - 4u;

            uint32_t src_obj = FIELD(uint32_t, obj2, 0x08);
            uint32_t tsrc = CALL_THIS(0x496c00, src_obj);
            uint32_t src_base = CALL_THIS(0x497810, src_obj);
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

    CALL_THIS(0x5451e0, subp, o50, o54);

    {
        uint32_t obj8 = FIELD(uint32_t, self, 0x08);
        uint32_t vt8 = FIELD(uint32_t, (void *)obj8, 0x00);
        uint32_t ret = CALL_THIS(FIELD(uint32_t, (void *)vt8, 0x90), obj8);
        *(uint8_t *)ret = 1;
    }

    CALL_THIS(0x4969f0, (uint32_t)obj2);
    CALL_THIS(0x4969f0, (uint32_t)obj1);
    return 0u;
}
