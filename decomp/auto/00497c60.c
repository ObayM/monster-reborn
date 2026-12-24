#include "../decomp.h"

static int32_t add32_497c60(int32_t a, int32_t b) {
    return (int32_t)((uint32_t)a + (uint32_t)b);
}

static int32_t sub32_497c60(int32_t a, int32_t b) {
    return (int32_t)((uint32_t)a - (uint32_t)b);
}

static int32_t mul32_497c60(int32_t a, int32_t b) {
    return (int32_t)((uint32_t)a * (uint32_t)b);
}

static int32_t neg32_497c60(int32_t a) {
    return (int32_t)(0u - (uint32_t)a);
}

static int32_t shl1_497c60(int32_t a) {
    return (int32_t)((uint32_t)a << 1);
}

/* Updates and clips the object's stored source and destination rectangles. */
GAME_FN(0x497c60, THISCALL, uint32_t, Rect_UpdateClipped_497c60,
        (uint8_t *self, uint8_t *param2, int32_t param3, int32_t param4,
         int32_t *param5, int32_t *param6, int32_t *param7))
{
    int32_t tmp;
    int same;

    if (param5 == 0) {
        uint8_t *src = (uint8_t *)(FIELD(uint32_t, param2, 8) + 0xcu);
        tmp = FIELD(int32_t, src, 0x0);
        FIELD(int32_t, self, 0x68) = tmp;
        tmp = FIELD(int32_t, src, 0x4);
        FIELD(int32_t, self, 0x6c) = tmp;
        tmp = FIELD(int32_t, src, 0x8);
        FIELD(int32_t, self, 0x70) = tmp;
        tmp = FIELD(int32_t, src, 0xc);
        FIELD(int32_t, self, 0x74) = tmp;
    }
    else {
        tmp = param5[0];
        FIELD(int32_t, self, 0x68) = tmp;
        tmp = param5[1];
        FIELD(int32_t, self, 0x6c) = tmp;
        tmp = param5[2];
        FIELD(int32_t, self, 0x70) = tmp;
        tmp = param5[3];
        FIELD(int32_t, self, 0x74) = tmp;
        if (FIELD(int32_t, self, 0x68) > FIELD(int32_t, self, 0x70)) {
            return 1;
        }
    }

    int32_t *clip = param7;
    if (clip == 0) {
        clip = (int32_t *)(self + 0xc);
    }

    tmp = FIELD(int32_t, self, 0xc);
    if (sub32_497c60(clip[0], tmp) < 0) {
        clip[0] = tmp;
    }
    tmp = FIELD(int32_t, self, 0x10);
    if (sub32_497c60(clip[1], tmp) < 0) {
        clip[1] = tmp;
    }
    tmp = FIELD(int32_t, self, 0x14);
    if (sub32_497c60(clip[2], tmp) > 0) {
        clip[2] = tmp;
    }
    tmp = FIELD(int32_t, self, 0x18);
    if (sub32_497c60(clip[3], tmp) > 0) {
        clip[3] = tmp;
    }

    if (param6 == 0) {
        same = 1;
    }
    else {
        int32_t dw = sub32_497c60(FIELD(int32_t, self, 0x70),
                                  FIELD(int32_t, self, 0x68));
        if (param6[0] != dw) {
            same = 0;
        }
        else {
            int32_t dh = sub32_497c60(FIELD(int32_t, self, 0x74),
                                      FIELD(int32_t, self, 0x6c));
            same = (param6[1] == dh);
        }
    }

    if (same) {
        int32_t srcRight = FIELD(int32_t, self, 0x70);
        int32_t srcLeft = FIELD(int32_t, self, 0x68);
        int32_t srcBottom = FIELD(int32_t, self, 0x74);
        int32_t srcTop = FIELD(int32_t, self, 0x6c);
        int32_t srcW = sub32_497c60(srcRight, srcLeft);
        int32_t srcH = sub32_497c60(srcBottom, srcTop);

        FIELD(uint8_t, self, 0x89) = 1;
        int32_t bottomArg = add32_497c60(srcH, param4);
        int32_t rightArg = add32_497c60(param3, srcW);
        CALL_STD(GAME_VAR(uint32_t, 0x5da2ac),
                 (uint32_t)(self + 0x78), param3, param4, rightArg, bottomArg);

        int32_t deltaL = sub32_497c60(clip[0], param3);
        if (deltaL > 0) {
            FIELD(int32_t, self, 0x70) =
                sub32_497c60(FIELD(int32_t, self, 0x70), deltaL);
            int32_t c0 = clip[0];
            FIELD(int32_t, self, 0x78) = c0;
        }

        int32_t deltaT = sub32_497c60(clip[1], param4);
        if (deltaT > 0) {
            FIELD(int32_t, self, 0x6c) =
                add32_497c60(FIELD(int32_t, self, 0x6c), deltaT);
            int32_t c1 = clip[1];
            FIELD(int32_t, self, 0x7c) = c1;
        }

        int32_t rimW = add32_497c60(sub32_497c60(srcW, clip[2]), param3);
        if (rimW > 0) {
            FIELD(int32_t, self, 0x68) =
                add32_497c60(FIELD(int32_t, self, 0x68), rimW);
            int32_t c2 = clip[2];
            FIELD(int32_t, self, 0x80) = c2;
        }

        int32_t rimH = add32_497c60(sub32_497c60(srcH, clip[3]), param4);
        if (rimH > 0) {
            FIELD(int32_t, self, 0x74) =
                sub32_497c60(FIELD(int32_t, self, 0x74), rimH);
            int32_t c3 = clip[3];
            FIELD(int32_t, self, 0x84) = c3;
        }

        if (FIELD(int32_t, self, 0x68) >= FIELD(int32_t, self, 0x70)) {
            return 1;
        }
        if (FIELD(int32_t, self, 0x6c) >= FIELD(int32_t, self, 0x74)) {
            return 1;
        }
        return 0;
    }
    else {
        FIELD(uint8_t, self, 0x89) = 0;
        int32_t bottomArg = add32_497c60(param6[1], param4);
        int32_t rightArg = add32_497c60(param6[0], param3);
        CALL_STD(GAME_VAR(uint32_t, 0x5da2ac),
                 (uint32_t)(self + 0x78), param3, param4, rightArg, bottomArg);

        int32_t rectLeft = FIELD(int32_t, self, 0x78);
        int32_t rectRight = FIELD(int32_t, self, 0x80);
        int32_t rectTop = FIELD(int32_t, self, 0x7c);
        int32_t srcLeft = FIELD(int32_t, self, 0x68);
        int32_t A = sub32_497c60(rectLeft, rectRight);
        int32_t rectBottom = FIELD(int32_t, self, 0x84);
        int32_t srcTop = FIELD(int32_t, self, 0x6c);
        int32_t B = sub32_497c60(rectTop, rectBottom);
        int32_t srcRight = FIELD(int32_t, self, 0x70);
        int32_t srcW = sub32_497c60(srcRight, srcLeft);
        int32_t srcBottom = FIELD(int32_t, self, 0x74);
        int32_t srcH = sub32_497c60(srcBottom, srcTop);

        FIELD(int32_t, self, 0x9c) = B;
        int32_t A2 = add32_497c60(A, A);
        int32_t B2 = add32_497c60(B, B);
        FIELD(int32_t, self, 0x8c) = A;
        int32_t negA2 = neg32_497c60(A2);
        int32_t srcW2 = shl1_497c60(srcW);
        int32_t srcH2 = shl1_497c60(srcH);
        int32_t negB2 = neg32_497c60(B2);
        FIELD(int32_t, self, 0x90) = srcW2;
        FIELD(int32_t, self, 0xa0) = srcH2;
        FIELD(int32_t, self, 0x94) = negA2;
        FIELD(int32_t, self, 0xa4) = negB2;
        if (negA2 == 0) {
            return 1;
        }
        if (negB2 == 0) {
            return 1;
        }

        int32_t deltaL = sub32_497c60(clip[0], rectLeft);
        if (deltaL > 0) {
            int32_t acc = add32_497c60(mul32_497c60(srcW2, deltaL), A);
            FIELD(int32_t, self, 0x8c) = acc;
            if (acc > 0) {
                int32_t q = acc / negA2;
                q = add32_497c60(q, 1);
                int32_t prod = mul32_497c60(negA2, q);
                int32_t newRight = sub32_497c60(srcRight, q);
                int32_t newAcc = sub32_497c60(FIELD(int32_t, self, 0x8c), prod);
                FIELD(int32_t, self, 0x70) = newRight;
                FIELD(int32_t, self, 0x8c) = newAcc;
            }
            int32_t c0 = clip[0];
            FIELD(int32_t, self, 0x78) = c0;
        }

        int32_t deltaT = sub32_497c60(clip[1], FIELD(int32_t, self, 0x7c));
        if (deltaT > 0) {
            int32_t acc = add32_497c60(mul32_497c60(srcH2, deltaT), B);
            FIELD(int32_t, self, 0x9c) = acc;
            if (acc > 0) {
                int32_t q = acc / negB2;
                q = add32_497c60(q, 1);
                int32_t prod = mul32_497c60(negB2, q);
                int32_t newTop = add32_497c60(FIELD(int32_t, self, 0x6c), q);
                int32_t newAcc = sub32_497c60(FIELD(int32_t, self, 0x9c), prod);
                FIELD(int32_t, self, 0x6c) = newTop;
                FIELD(int32_t, self, 0x9c) = newAcc;
            }
            int32_t c1 = clip[1];
            FIELD(int32_t, self, 0x7c) = c1;
        }

        int32_t c2 = clip[2];
        if (sub32_497c60(rectRight, c2) > 0) {
            FIELD(int32_t, self, 0x80) = c2;
        }

        int32_t c3 = clip[3];
        if (sub32_497c60(rectBottom, c3) > 0) {
            FIELD(int32_t, self, 0x84) = c3;
        }

        if (srcLeft >= FIELD(int32_t, self, 0x70)) {
            return 1;
        }
        if (FIELD(int32_t, self, 0x6c) >= FIELD(int32_t, self, 0x74)) {
            return 1;
        }
        if (FIELD(int32_t, self, 0x78) >= FIELD(int32_t, self, 0x80)) {
            return 1;
        }
        if (FIELD(int32_t, self, 0x7c) >= FIELD(int32_t, self, 0x84)) {
            return 1;
        }

        int32_t numW = FIELD(int32_t, self, 0x90);
        int32_t denW = FIELD(int32_t, self, 0x94);
        int32_t qW = numW / denW;
        FIELD(int32_t, self, 0x98) = qW;
        int32_t remW = sub32_497c60(numW, mul32_497c60(qW, denW));

        int32_t denH = FIELD(int32_t, self, 0xa4);
        FIELD(int32_t, self, 0x90) = remW;

        int32_t numH = FIELD(int32_t, self, 0xa0);
        int32_t qH = numH / denH;
        FIELD(int32_t, self, 0xa8) = qH;
        int32_t remH = sub32_497c60(numH, mul32_497c60(qH, denH));

        int32_t v9c = FIELD(int32_t, self, 0x9c);
        FIELD(int32_t, self, 0xa0) = remH;

        int32_t v8c = FIELD(int32_t, self, 0x8c);
        v8c = sub32_497c60(v8c, 1);
        v9c = sub32_497c60(v9c, 1);
        FIELD(int32_t, self, 0x8c) = v8c;
        FIELD(int32_t, self, 0x9c) = v9c;
        return 0;
    }
}
