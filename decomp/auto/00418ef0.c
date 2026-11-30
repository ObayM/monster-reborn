#include "../decomp.h"

/* draws a card/sprite object (rotated, scaled or flipped depending on state) through the render object param_2 */
static uint32_t vfn_418ef0(uint32_t o, uint32_t off) {
    uint32_t vt = FIELD(uint32_t, (uint8_t *)o, 0);
    return FIELD(uint32_t, (uint8_t *)vt, off);
}

static int32_t tbl_418ef0(uint32_t i) {
    return GAME_VAR(int32_t, 0xa52ee8 + i * 4);
}

static uint32_t pick_ecx_418ef0(uint8_t *self) {
    if (FIELD(int32_t, self, 0x48) < 0x80)
        return GAME_VAR(uint32_t, 0x5f2fd4);
    return (uint32_t)(self + 0x54);
}

GAME_FN(0x418ef0, THISCALL, void, Sprite_Draw_418ef0, (uint8_t *self, uint32_t param_2)) {
    int32_t L[2];   /* 0x10, 0x14 */
    int32_t M[3];   /* 0x1c, 0x20, 0x24 */
    int32_t x, y;
    uint32_t obj;

    if (FIELD(uint8_t, self, 0x20) == 0)
        return;

    y = FIELD(int32_t, self, 0x34);
    x = FIELD(int32_t, self, 0x30);

    if (FIELD(int32_t, self, 0x18) == 5) {
        uint32_t ecx = pick_ecx_418ef0(self);
        int32_t a40 = FIELD(int32_t, self, 0x40);
        uint32_t arg = (uint32_t)((((int32_t)(a40 + ((a40 >> 31) & 0x7f))) >> 7) * 90);
        uint32_t w;
        if ((FIELD(uint8_t, self, 0x24) & 0x3e) == 0x16)
            obj = CALL_THIS(0x41f130, ecx, arg);
        else
            obj = CALL_THIS(0x41f2e0, ecx, arg);
        CALL_THIS(vfn_418ef0(obj, 0x38), obj, (uint32_t)&L[1], (uint32_t)&L[0]);
        w = FIELD(uint16_t, self, 0x24);
        if ((w & 0x3e) == 0x16) {
            int32_t v = FIELD(int32_t, self, 0x1c);
            uint32_t g = GAME_VAR(uint32_t, 0x5db570);
            int32_t tb = tbl_418ef0((uint32_t)((v / 2) - 0x80) & 0x1ff);
            uint32_t flip = (((uint8_t)~GAME_VAR(uint8_t, 0xa54e5c)) & 1) ^ ((~w) & 1);
            uint32_t sc = (1 - (flip << 1));
            int32_t ry, rx;
            M[2] = tb;
            sc = sc * (uint32_t)tb;
            sc = sc * (uint32_t)L[0];
            ry = ((int32_t)sc >> 16) - (L[0] / 2) + y;
            rx = ((int32_t)(((g - (uint32_t)x) * (uint32_t)M[2]) << 1) >> 16) - (L[1] / 2) + x;
            CALL_THIS(vfn_418ef0(param_2, 0xc), param_2, obj, (uint32_t)rx, (uint32_t)ry, 0, 0, 0);
            if (FIELD(int32_t, self, 0x1c) == 0x100) {
                uint32_t ww = FIELD(uint16_t, self, 0x24);
                uint32_t a = ww & 1;
                uint32_t idx = ((ww >> 6) & 0xff) + a * 849;
                CALL_THIS(vfn_418ef0((uint32_t)self, 0x10), (uint32_t)self,
                          GAME_VAR(uint32_t, 0xa56434 + idx * 4) & 0xfff);
            }
            return;
        } else {
            int32_t v = FIELD(int32_t, self, 0x1c);
            int32_t s = tbl_418ef0((uint32_t)v & 0x1ff);
            int32_t sc = (tbl_418ef0((uint32_t)((v / 2) - 0x80) & 0x1ff) >> 1) + 0x10000;
            int32_t sw, sh;
            if (s < 0) M[2] = 0; else M[2] = s >> 8;
            sh = (int32_t)((uint32_t)sc * (uint32_t)L[0]);
            sw = (int32_t)((uint32_t)sc * (uint32_t)L[1]);
            sh >>= 16;
            M[1] = sh;
            sw >>= 16;
            M[0] = sw;
            CALL_THIS(vfn_418ef0(param_2, 0x18), param_2, obj,
                      (uint32_t)(x - (sw / 2)), (uint32_t)(y - (sh / 2)),
                      (uint32_t)M[2], 0, (uint32_t)&M[0], 0);
            return;
        }
    } else {
        uint32_t ecx;
        uint32_t edi;
        uint32_t al;
        uint32_t f, w;
        uint32_t g, o50, o2;
        volatile int32_t idx;

        if (FIELD(int32_t, self, 0x14) != 0x100) {
            int32_t e48, u6;
            if ((FIELD(uint8_t, self, 0x26) & 0x3e) == 0x16 ||
                (FIELD(uint8_t, self, 0x24) & 0x3e) == 0x16) {
                ecx = pick_ecx_418ef0(self);
                obj = CALL_THIS(0x41f130, ecx, 0);
            } else {
                ecx = pick_ecx_418ef0(self);
                obj = CALL_THIS(0x41f2e0, ecx, 0);
            }
            e48 = FIELD(int32_t, self, 0x48);
            if (e48 > 0x80) u6 = 0x100 - e48; else u6 = e48;
            {
                uint32_t e44 = FIELD(uint32_t, self, 0x44);
                if (e44 == 0x10000 && FIELD(int32_t, self, 0x40) == 0 && (e48 & 0xff) == 0) {
                    CALL_THIS(vfn_418ef0(obj, 0x38), obj, (uint32_t)&L[1], (uint32_t)&L[0]);
                    x = x + (-(L[1] / 2));
                    CALL_THIS(0x4ad9c0, param_2, obj, (uint32_t)x, (uint32_t)(y + (-(L[0] / 2))), 0, 0, 0);
                    return;
                }
                {
                    uint32_t mul = CALL_STD(GAME_VAR(uint32_t, 0x5da1e0), e44,
                                            (uint32_t)tbl_418ef0((uint32_t)u6 & 0x1ff), 0x10000);
                    CALL_CDECL(0x422a20, param_2, obj, (uint32_t)x, (uint32_t)y,
                               FIELD(uint32_t, self, 0x40), mul, e44, 0);
                }
            }
            return;
        }

        if (FIELD(int32_t, self, 0x18) == 2) {
            int32_t v = FIELD(int32_t, self, 0x1c);
            int32_t e = (v + ((v >> 31) & 0xf)) >> 4;
            if (e & 1) e = -((v + ((v >> 31) & 0xf)) >> 4);
            x += e / 2;
        }
        {
            int32_t a40 = FIELD(int32_t, self, 0x40);
            uint32_t arg = (uint32_t)((((int32_t)(a40 + ((a40 >> 31) & 0x7f))) >> 7) * 90);
            ecx = pick_ecx_418ef0(self);
            if ((FIELD(uint8_t, self, 0x24) & 0x3e) == 0x16)
                obj = CALL_THIS(0x41f130, ecx, arg);
            else
                obj = CALL_THIS(0x41f2e0, ecx, arg);
        }
        CALL_THIS(vfn_418ef0(obj, 0x38), obj, (uint32_t)&L[1], (uint32_t)&L[0]);
        edi = param_2;
        CALL_THIS(0x4ad9c0, edi, obj, (uint32_t)(x - (L[1] / 2)), (uint32_t)(y - (L[0] / 2)), 0, 0, 0);

        if (FIELD(int32_t, self, 0x18) == 1) {
            int32_t v = FIELD(int32_t, self, 0x1c);
            al = (((v + ((v >> 31) & 0x1f)) >> 5) & 1);
        } else {
            al = 0;
        }

        if (GAME_VAR(uint32_t, 0x5f2fdc) == (uint32_t)self || al != 0) {
            if (GAME_VAR(uint8_t, 0x5f2fe0) != 0 || al != 0) {
                CALL_THIS(vfn_418ef0(edi, 0xac), edi, obj,
                          (uint32_t)(x - (L[1] / 2)), (uint32_t)(y - (L[0] / 2)), 0x40, 0, 0, 0);
            }
            w = FIELD(uint16_t, self, 0x24);
            g = GAME_VAR(uint8_t, 0xa54e5c);
            f = ((~w) & 1) ^ (((uint8_t)~g) & 1);
            if ((((w ^ g) & 1) == 0 || (w & 0x8000) != 0) && (w & 0x3e) < 0x20) {
                uint32_t p = CALL_CDECL(0x5700f0, w & 1, (w >> 1) & 0x1f, (w >> 6) & 0xff);
                f = (((~FIELD(uint32_t, (uint8_t *)p, 0)) >> 12) & 1) ^
                    (((uint8_t)~GAME_VAR(uint8_t, 0xa54e5c)) & 1);
            }
            g = GAME_VAR(uint32_t, 0x5f2fd8);
            o50 = FIELD(uint32_t, (uint8_t *)g, 0x50);
            idx = (int32_t)((((FIELD(uint8_t, self, 0x24) & 0x3e) == 0x16) ? 1u : 0u) + f * 2);
            CALL_THIS(vfn_418ef0(o50, 0), o50, (uint32_t)&idx);
            CALL_THIS(vfn_418ef0(g, 8), g, (uint32_t)idx, 0xffffffff);
            FIELD(uint32_t, (uint8_t *)FIELD(uint32_t, (uint8_t *)g, 0x28), (uint32_t)idx * 4) = 0;
            o2 = FIELD(uint32_t, (uint8_t *)FIELD(uint32_t, (uint8_t *)g, 0x60), (uint32_t)idx * 8 + 4);
            CALL_THIS(vfn_418ef0(o2, 0x38), o2, (uint32_t)&M[2], (uint32_t)&M[0]);
            if (FIELD(uint8_t, self, 0x25) & 0x40) {
                int32_t a = M[2];
                int32_t c = M[0];
                M[0] = a;
                M[2] = c;
                CALL_CDECL(0x422540, param_2, o2, (uint32_t)(x - (c / 2)),
                           (uint32_t)(y - (a / 2)), 0x5a, 0x10000);
            } else {
                CALL_THIS(0x4b1760, param_2, o2, (uint32_t)(x - (M[2] / 2)),
                          (uint32_t)(y - (M[0] / 2)), 0, 0, 0);
            }
            edi = param_2;
        }
        CALL_THIS(0x4194d0, (uint32_t)self, edi);
    }
}
