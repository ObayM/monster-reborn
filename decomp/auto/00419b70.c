#include "../decomp.h"

#define RD(a,o)   (*(uint32_t *)((uintptr_t)(a) + (o)))
#define RD16(a,o) (*(uint16_t *)((uintptr_t)(a) + (o)))
#define RD8(a,o)  (*(uint8_t *)((uintptr_t)(a) + (o)))
#define VF(o,off) RD(RD((o),0),(off))

/* draws the level/rank icons for a card at a field slot (self+0x24 = slot info, arg = renderer) */
GAME_FN(0x419b70, THISCALL, void, CardView_DrawBonusIcons, (uint32_t self, uint32_t arg)) {
    uint32_t s[14] = {0};   /* s[i] is frame offset 0x10 + 4*i */
    uint32_t w = RD16(self, 0x24);
    uint32_t obj, o, q;
    int32_t sign, half, ebp, esi;

    if (((uint8_t)w & 0x3e) < 10) {
        CALL(Monster_CalcStats, w & 1, ((w >> 6) & 0xff) + ((w >> 1) & 0x1f), &s[7]);
        {
            uint32_t v = (uint32_t)(uint16_t)(s[7] >> 16);
            s[2] = v >> 8;
            s[1] = v & 0xff;
        }
    } else {
        uint32_t code, p, idx, off;
        s[1] = 0;
        s[2] = 0;
        code = CALL(Card_Kind, RD(self, 0x10)) & 0xffff;
        w = RD16(self, 0x24);
        p = w & 1;
        idx = ((w >> 6) & 0xff) + ((w >> 1) & 0x1f);
        off = idx * 0x90 + p * 0xd44;
        if ((int32_t)code > 0x48a) {
            if (code == 0x5a8) {
                s[2] = RD16(ADDR(Place_Value), off);
            }
        } else if (code == 0x48a) {
            uint32_t count = RD16(ADDR(Place_LinkCount), off);
            if ((int32_t)count > 0) {
                uint32_t j = 0;
                uint32_t pp = ADDR(Place_LinkKind) + off;
                do {
                    if ((RD8(pp, 0) & 0xf) == 9) {
                        int32_t W = (int32_t)GAME_VAR(uint32_t, ADDR(CardArt_MiniWidth));
                        int32_t H = (int32_t)GAME_VAR(uint32_t, ADDR(CardArt_MiniHeight));
                        s[5] = (uint32_t)(W / 2);
                        s[6] = (uint32_t)(H / 2);
                        obj = (uint32_t)CardArt_MiniList;
                        s[0] = RD16(ADDR(Place_LinkFrom), off + 2 * j);
                        CALL_THIS(VF(RD(obj, 0x50), 0), RD(obj, 0x50), &s[0]);
                        CALL_THIS(VF(obj, 8), obj, s[0], 0xffffffff);
                        RD(RD(obj, 0x28), s[0] * 4) = 0;
                        CALL_THIS(VF(arg, 0xc), arg,
                                  RD(RD(obj, 0x60), 4 + s[0] * 8),
                                  RD(self, 0x30), RD(self, 0x34), 0, &s[5], 0);
                        return;
                    }
                    j++;
                    pp += 2;
                } while ((int32_t)j < (int32_t)count);
            }
        } else if ((int32_t)code >= 0x479 && (int32_t)code <= 0x47a) {
            s[1] = RD16(ADDR(Place_Value), off);
        }
    }

    s[7] = GAME_VAR(uint32_t, ADDR(CardArt_MiniWidth));
    {
        uint32_t b = Duel_Seats;
        uint32_t w2 = RD16(self, 0x24);
        sign = 1 - 2 * (int32_t)(((~b) & 1) ^ ((~w2) & 1));
    }
    half = ((int32_t)GAME_VAR(uint32_t, ADDR(CardArt_MiniHeight)) * sign) / 2;
    ebp = (int32_t)RD(self, 0x34) - half;
    s[5] = (uint32_t)sign;

    if (s[1] != 0 && (int32_t)s[1] < 0x15) {
        uint32_t A = s[1];
        uint32_t r = CALL(Card_Type, RD(self, 0x10)) & 0xffff;
        if (A != r) {
            obj = (uint32_t)CardView_Icons;
            s[0] = 5;
            CALL_THIS(VF(RD(obj, 0x50), 0), RD(obj, 0x50), &s[0]);
            CALL_THIS(VF(obj, 8), obj, s[0], 0xffffffff);
            RD(RD(obj, 0x28), s[0] * 4) = 0;
            o = RD(RD(obj, 0x60), 4 + s[0] * 8);
            CALL_THIS(VF(o, 0x38), o, &s[3], &s[4]);
            obj = (uint32_t)CardView_Icons;
            q = (uint32_t)((int32_t)s[3] / (int32_t)RD(RD(obj, 8), 0x2c));
            s[11] = 0;
            s[1] = 5;
            s[10] = (A - 1) * q;
            s[3] = q;
            s[12] = A * q;
            s[13] = s[4];
            esi = (int32_t)RD(self, 0x30) - (((int32_t)s[7] * sign) / 2);
            CALL_THIS(VF(RD(obj, 0x50), 0), RD(obj, 0x50), &s[1]);
            CALL_THIS(VF(obj, 8), obj, s[1], 0xffffffff);
            RD(RD(obj, 0x28), s[1] * 4) = 0;
            CALL_THIS(VF(arg, 0x4c), arg,
                      RD(RD(obj, 0x60), 4 + s[1] * 8),
                      (uint32_t)(esi - (int32_t)s[3] / 2),
                      (uint32_t)(ebp - (int32_t)s[4] / 2),
                      &s[10], 0, 0);
        }
    }

    if (s[2] != 0 && (int32_t)s[2] < 7) {
        uint32_t B = s[2];
        uint32_t r = CALL(Card_Attribute, RD(self, 0x10)) & 0xffff;
        if (B != r) {
            obj = (uint32_t)CardView_Icons;
            s[1] = 4;
            CALL_THIS(VF(RD(obj, 0x50), 0), RD(obj, 0x50), &s[1]);
            CALL_THIS(VF(obj, 8), obj, s[1], 0xffffffff);
            RD(RD(obj, 0x28), s[1] * 4) = 0;
            o = RD(RD(obj, 0x60), 4 + s[1] * 8);
            CALL_THIS(VF(o, 0x38), o, &s[3], &s[4]);
            obj = (uint32_t)CardView_Icons;
            q = (uint32_t)((int32_t)s[3] / (int32_t)RD(RD(obj, 8), 0x24));
            s[11] = 0;
            s[2] = 4;
            s[10] = (B - 1) * q;
            s[3] = q;
            s[12] = B * q;
            s[13] = s[4];
            esi = (((int32_t)s[7] * sign) / 2) + (int32_t)RD(self, 0x30);
            CALL_THIS(VF(RD(obj, 0x50), 0), RD(obj, 0x50), &s[2]);
            CALL_THIS(VF(obj, 8), obj, s[2], 0xffffffff);
            RD(RD(obj, 0x28), s[2] * 4) = 0;
            ebp = ebp - (int32_t)s[4] / 2;
            esi = esi - (int32_t)s[3] / 2;
            CALL_THIS(VF(arg, 0x4c), arg,
                      RD(RD(obj, 0x60), 4 + s[2] * 8),
                      (uint32_t)esi, (uint32_t)ebp,
                      &s[10], 0, 0);
        }
    }
}
