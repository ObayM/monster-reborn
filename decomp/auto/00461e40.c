#include "../decomp.h"

/* draws a three-part (left cap, stretched middle, right cap) element onto a target surface */
static void ThreePart_Blit_461e40(uint32_t *target, uint32_t *obj, const int32_t *src,
                                  uint32_t outA, uint32_t outB, int32_t out4, int32_t v, int swapRects) {
    int32_t left[4], mid[4], right[4];
    int32_t w = src[2] - src[0];
    int32_t t = (int32_t)((uint32_t)(w - 0x78) * (uint32_t)v);
    int32_t e = (t + ((t >> 31) & 0x7f)) >> 7;
    int32_t q = (e - (e >> 31)) >> 1;
    int32_t h = (w - (w >> 31)) >> 1;
    int32_t x = h - q;

    left[0] = src[0];
    left[1] = src[1];
    left[2] = src[0] + 0x3c;
    left[3] = src[3];

    right[0] = src[2] - 0x3c;
    right[1] = src[1];
    right[2] = src[2];
    right[3] = src[3];

    mid[0] = (h - q) + src[0];
    mid[1] = src[1];
    mid[2] = (q - h) + src[2];
    mid[3] = src[3];

    (void)swapRects;
    CALL_THIS(((uint32_t *)*target)[0x10 / 4], target, (uint32_t)obj, (uint32_t)(x + (int32_t)outA), outB,
              (uint32_t)out4, (uint32_t)mid, 0, 0);
    CALL_THIS(((uint32_t *)*target)[0x10 / 4], target, (uint32_t)obj, (uint32_t)(x + (int32_t)outA - 0x3c), outB,
              (uint32_t)out4, (uint32_t)left, 0, 0);
    CALL_THIS(((uint32_t *)*target)[0x10 / 4], target, (uint32_t)obj, (uint32_t)(q + h + (int32_t)outA), outB,
              (uint32_t)out4, (uint32_t)right, 0, 0);
}

/* draws a UI element onto target using obj, optionally split into three parts */
GAME_FN(0x461e40, THISCALL, void, ThreePart_Draw_461e40, (uint32_t *self, uint32_t *target, uint32_t *obj)) {
    int32_t loc1c[2];
    int32_t loc24[2];
    int32_t loc2c[4];
    int32_t loc14;
    uint32_t outA;
    uint32_t outB = (uint32_t)obj;

    CALL_THIS(((uint32_t *)*self)[0x1c / 4], self, (uint32_t)obj);
    CALL_THIS(((uint32_t *)*obj)[0x64 / 4], obj, 0, 0);
    CALL_THIS(0x461c40, self, (uint32_t)loc1c, (uint32_t)loc2c, (uint32_t)loc24, (uint32_t)&loc14);
    CALL_THIS(0x4618f0, self, (uint32_t)&outA, (uint32_t)&outB);

    if (FIELD(int32_t, self, 0xec) == 1) {
        int32_t kind = FIELD(int32_t, self, 0xc4);
        switch (kind) {
        case 1: {
            int32_t v = FIELD(int32_t, self, 0xc0);
            if (v >= 0x80) v = 0x80;
            ThreePart_Blit_461e40(target, obj, loc2c, outA, outB, loc14, v, 1);
            return;
        }
        case 2:
            CALL_THIS(((uint32_t *)*target)[0x8 / 4], target, (uint32_t)obj, outA, outB, 0, 0, 0);
            return;
        case 3:
        case 5: {
            int32_t d = (int32_t)(0x80u - (uint32_t)FIELD(int32_t, self, 0xc0));
            int32_t v = (d > 0) ? d : 0;
            ThreePart_Blit_461e40(target, obj, loc2c, outA, outB, loc14, v, 0);
            return;
        }
        default:
            return;
        }
    } else {
        int32_t kind = FIELD(int32_t, self, 0xc4);
        switch (kind) {
        case 1:
        case 3:
        case 5:
            CALL_THIS(((uint32_t *)*target)[0x10 / 4], target, (uint32_t)obj, (uint32_t)(loc1c[0] + (int32_t)outA),
                      (uint32_t)(loc1c[1] + (int32_t)outB), (uint32_t)loc14, (uint32_t)loc2c,
                      (uint32_t)loc24, 0);
            return;
        case 2:
            CALL_THIS(((uint32_t *)*target)[0x8 / 4], target, (uint32_t)obj, outA, outB, 0, 0, 0);
            return;
        default:
            return;
        }
    }
}
