#include "../decomp.h"

typedef struct SortRec {
    uint32_t idx;
    uint32_t x;
    uint32_t y;
} SortRec;
_Static_assert(offsetof(SortRec, idx) == 0 && offsetof(SortRec, x) == 4 &&
               offsetof(SortRec, y) == 8 && sizeof(SortRec) == 0xc, "SortRec");

static uint32_t Rd32(uint32_t addr) {
    return *(const volatile uint32_t *)(uintptr_t)addr;
}

static void Wr32(uint32_t addr, uint32_t val) {
    *(volatile uint32_t *)(uintptr_t)addr = val;
}

static uint32_t Sar32(uint32_t v, unsigned n) {
    if (n == 0) return v;
    uint32_t sign = (v & 0x80000000u) ? (~0u << (32 - n)) : 0u;
    return (v >> n) | sign;
}

static uint32_t DivSignLow20(uint32_t v, uint32_t d) {
    uint32_t low = v << 20;
    int64_t num = (v & 0x80000000u)
                    ? ((int64_t)low - 4294967296LL)
                    : (int64_t)low;
    return (uint32_t)(num / (int64_t)(int32_t)d);
}

static uint32_t DivFull20(uint32_t v, uint32_t d) {
    int64_t num = (int64_t)(int32_t)v * 1048576LL;
    return (uint32_t)(num / (int64_t)(int32_t)d);
}

typedef struct BandState {
    uint32_t count;
    uint32_t row;
    uint32_t leftClip;
    uint32_t rightClip;
    uint32_t top;
    uint32_t bottom;
    uint32_t stride;
    uint32_t leftFixed;
    uint32_t rightFixed;
    uint32_t leftSlope;
    uint32_t rightSlope;
    uint32_t u;
    uint32_t v;
    uint32_t du;
    uint32_t dv;
    uint32_t u2;
    uint32_t v2;
    uint32_t du2;
    uint32_t dv2;
    uint32_t stepU;
    uint32_t stepV;
    uint32_t denomAdjust;
    uint32_t texRows;
    uint32_t transparent;
    uint32_t minU;
    uint32_t minV;
    uint32_t maxU;
    uint32_t maxV;
} BandState;

static void RunBand_49eab0(BandState *b) {
    while (b->count != 0) {
        b->u -= b->du;
        b->v -= b->dv;
        b->u2 -= b->du2;
        b->v2 -= b->dv2;

        b->row += b->stride;
        b->leftClip += b->stride;
        b->rightClip += b->stride;

        b->leftFixed -= b->leftSlope;
        b->rightFixed -= b->rightSlope;

        uint32_t lm = b->leftFixed & 0xfff00000u;
        uint32_t rm = b->rightFixed & 0xfff00000u;
        uint32_t delta = rm - lm;

        if ((int32_t)delta >= 0) {
            uint32_t n = Sar32(delta, 20);
            if (n != 0) {
                uint32_t edi = b->row;
                if (edi >= b->top && edi < b->bottom) {
                    edi += Sar32(lm, 18);

                    if (n > 1u) {
                        uint32_t den = delta - b->denomAdjust;
                        b->stepU = DivFull20(b->u - b->u2, den);
                        b->stepV = DivFull20(b->v - b->v2, den);
                    }

                    int ok = 1;
                    uint32_t end = edi + n * 4u;
                    if (end > b->rightClip) {
                        uint32_t excess = Sar32(end - b->rightClip, 2);
                        uint32_t oldn = n;
                        n = oldn - excess;
                        if (oldn <= excess) ok = 0;
                    }

                    if (ok) {
                        uint32_t curU = b->u;
                        uint32_t curV = b->v;

                        while (edi < b->leftClip) {
                            curU -= b->stepU;
                            curV -= b->stepV;
                            edi += 4u;
                            --n;
                            if (n == 0) {
                                ok = 0;
                                break;
                            }
                        }

                        if (ok) {
                            for (;;) {
                                uint32_t u = Sar32(curU, 20);
                                uint32_t v = Sar32(curV, 20);

                                if (!(u < b->minU || v < b->minV ||
                                      u >= b->maxU || v >= b->maxV)) {
                                    uint32_t line = Rd32(b->texRows + v * 4u);
                                    uint32_t tex = Rd32(line + u * 4u);
                                    if (tex != b->transparent) {
                                        Wr32(edi, tex);
                                    }
                                }

                                curU -= b->stepU;
                                curV -= b->stepV;
                                edi += 4u;
                                --n;
                                if (n == 0) break;
                            }
                        }
                    }
                }
            }
        }

        --b->count;
    }
}

/* rasterizes a clipped textured quad span */
GAME_FN(0x49eab0, THISCALL, uint32_t, Canvas_DrawQuadKeyed,
        (uint32_t self, uint32_t arg_ctx, uint32_t arg_uv,
         uint32_t arg_pos, uint32_t arg_params, uint32_t arg_flag)) {
    uint32_t paramsPtr = arg_params;
    uint32_t ctxPtr = arg_ctx;
    uint32_t uvPtr = arg_uv;
    uint32_t posPtr = arg_pos;

    if (paramsPtr == 0) {
        paramsPtr = CALL(Canvas_GetBounds, self);
    }

    SortRec rec[4];
    for (uint32_t i = 0; i < 4; ++i) {
        rec[i].idx = i;
        rec[i].x = Rd32(posPtr + i * 8u);
        rec[i].y = Rd32(posPtr + i * 8u + 4u);
    }
    CALL(Qsort_Sort, (uint32_t)(uintptr_t)rec, 4u, 0xcu, AT_CmpRec_Compare);

    uint32_t idx0 = rec[0].idx, x0 = rec[0].x, y0 = rec[0].y;
    uint32_t idx1 = rec[1].idx, x1 = rec[1].x, y1 = rec[1].y;
    uint32_t idx2 = rec[2].idx, x2 = rec[2].x, y2 = rec[2].y;
    uint32_t y3 = rec[3].y;

    uint32_t md0 = y1 - y0;
    uint32_t mcc = y2 - y1;
    uint32_t mc8 = y3 - y2;

    uint32_t ofs = (idx0 + idx0 * 2u) << 2;
    uint32_t t1 = Rd32(ADDR(Canvas_QuadKeyedCornerA) + ofs);
    uint32_t t2 = Rd32(ADDR(Canvas_QuadKeyedCornerB) + ofs);

    uint32_t p0x = Rd32(posPtr + idx0 * 8u);
    uint32_t p0y = Rd32(posPtr + idx0 * 8u + 4u);

    uint32_t eax = (Rd32(posPtr + t2 * 8u + 4u) - p0y) *
                   (Rd32(posPtr + t1 * 8u) - p0x);
    uint32_t ecx = (Rd32(posPtr + t1 * 8u + 4u) - p0y) *
                   (Rd32(posPtr + t2 * 8u) - p0x);
    uint32_t diff = ecx - eax;

    uint32_t chosen, other;
    if ((int32_t)diff < 0) {
        chosen = t1;
        other = t2;
    } else {
        chosen = t2;
        other = t1;
    }

    uint32_t third = Rd32(ADDR(Canvas_QuadKeyedCornerD) + ofs);

    uint32_t posOtherY = Rd32(posPtr + other * 8u + 4u);
    uint32_t m5c = posOtherY - y0;
    uint32_t posChosenY = Rd32(posPtr + chosen * 8u + 4u);
    uint32_t m68 = posChosenY - y0;
    uint32_t posOtherX = Rd32(posPtr + other * 8u);
    uint32_t m144 = x0 - posOtherX;
    uint32_t posChosenX = Rd32(posPtr + chosen * 8u);
    uint32_t m13c = x0 - posChosenX;

    uint32_t uv0x = Rd32(uvPtr + idx0 * 8u);
    uint32_t uv0y = Rd32(uvPtr + idx0 * 8u + 4u);
    uint32_t uvOtherX = Rd32(uvPtr + other * 8u);
    uint32_t uvOtherY = Rd32(uvPtr + other * 8u + 4u);
    uint32_t uvChosenX = Rd32(uvPtr + chosen * 8u);
    uint32_t uvChosenY = Rd32(uvPtr + chosen * 8u + 4u);

    uint32_t mbc = uv0x - uvOtherX;
    uint32_t mb8 = uv0y - uvOtherY;
    uint32_t mb4 = uv0x - uvChosenX;
    uint32_t mb0 = uv0y - uvChosenY;

    uint32_t m58 = 0, m64 = 0;
    uint32_t m124 = 0, m9c = 0, m98 = 0, m12c = 0;
    uint32_t ma4 = 0, ma0 = 0, mac = 0, ma8 = 0;
    uint32_t m54 = 0, m60 = 0;
    uint32_t m114 = 0, m10c = 0;
    uint32_t m94 = 0, m90 = 0, m84 = 0, m80 = 0, m8c = 0, m88 = 0;

    if (idx1 == other) {
        uint32_t posThirdY = Rd32(posPtr + third * 8u + 4u);
        uint32_t posThirdX = Rd32(posPtr + third * 8u);
        uint32_t uvThirdX = Rd32(uvPtr + third * 8u);
        uint32_t uvThirdY = Rd32(uvPtr + third * 8u + 4u);

        m58 = posThirdY - y1;
        m12c = x1 - posThirdX;
        ma8 = uvOtherY;
        mac = uvOtherX;
        ma4 = uvOtherX - uvThirdX;
        ma0 = uvOtherY - uvThirdY;

        if (idx2 == chosen) {
            m54 = 0;
            m60 = posThirdY - y2;
            m114 = 0;
            m10c = x2 - posThirdX;
            m94 = uvChosenX;
            m90 = uvChosenY;
            m84 = uvChosenX - uvThirdX;
            m80 = uvChosenY - uvThirdY;
            m8c = 0;
            m88 = 0;
        } else {
            m54 = posChosenY - y2;
            m60 = 0;
            m114 = x2 - posChosenX;
            m10c = 0;
            m94 = uvThirdX;
            m90 = uvThirdY;
            m84 = 0;
            m80 = 0;
            m8c = uvThirdX - uvChosenX;
            m88 = uvThirdY - uvChosenY;
        }
    } else if (idx1 == chosen) {
        uint32_t posThirdY = Rd32(posPtr + third * 8u + 4u);
        uint32_t posThirdX = Rd32(posPtr + third * 8u);
        uint32_t uvThirdX = Rd32(uvPtr + third * 8u);
        uint32_t uvThirdY = Rd32(uvPtr + third * 8u + 4u);

        m64 = posThirdY - y1;
        m124 = x1 - posThirdX;
        ma8 = uvChosenY;
        mac = uvChosenX;
        m9c = uvChosenX - uvThirdX;
        m98 = uvChosenY - uvThirdY;

        if (idx2 == other) {
            m54 = posThirdY - y2;
            m60 = 0;
            m114 = x2 - posThirdX;
            m10c = 0;
            m94 = uvOtherX;
            m90 = uvOtherY;
            m84 = 0;
            m80 = 0;
            m8c = uvOtherX - uvThirdX;
            m88 = uvOtherY - uvThirdY;
        } else {
            m54 = 0;
            m60 = posOtherY - y2;
            m114 = 0;
            m10c = x2 - posOtherX;
            m94 = uvThirdX;
            m90 = uvThirdY;
            m84 = uvThirdX - uvOtherX;
            m80 = uvThirdY - uvOtherY;
            m8c = 0;
            m88 = 0;
        }
    } else {
        return 0;
    }

    uint32_t pfield = Rd32(ctxPtr + 8u);
    uint32_t stride = Rd32(self + 0x28u);
    uint32_t base = Rd32(self + 8u);

    uint32_t rowStart = (y0 - 1u) * stride + base;
    uint32_t texRows = Rd32(pfield + 0x20u);
    uint32_t transparent = Rd32(pfield + 0x50u);

    uint32_t params0 = Rd32(paramsPtr);
    uint32_t params1 = Rd32(paramsPtr + 4u);
    uint32_t params2 = Rd32(paramsPtr + 8u);
    uint32_t params3 = Rd32(paramsPtr + 0xcu);

    uint32_t top = params1 * stride + base;
    uint32_t bottom = params3 * stride + base;
    uint32_t leftClip = rowStart + params0 * 4u;
    uint32_t rightClip = rowStart + params2 * 4u;

    uint32_t minU = Rd32(pfield + 0xcu);
    uint32_t minV = Rd32(pfield + 0x10u);
    uint32_t maxU = Rd32(pfield + 0x14u);
    uint32_t maxV = Rd32(pfield + 0x18u);

    uint32_t denomAdjust = ((arg_flag & 0xffu) != 0) ? 0u : 0x100000u;

    uint32_t leftFixed, rightFixed;
    if (md0 != 0) {
        leftFixed = x0;
        rightFixed = x0;
    } else {
        leftFixed = x0;
        rightFixed = x0 - m13c;
    }
    leftFixed <<= 20;
    rightFixed <<= 20;

    uint32_t du = mbc;
    uint32_t dv = mb8;
    uint32_t u = uv0x;
    uint32_t v = uv0y;
    uint32_t du2 = mb4;
    uint32_t dv2 = mb0;
    uint32_t u2 = uv0x;
    uint32_t v2 = uv0y;
    uint32_t leftSlope = m144;
    uint32_t rightSlope = m13c;

    if (m5c != 0) {
        du = DivSignLow20(du, m5c);
        dv = DivSignLow20(dv, m5c);
        u <<= 20;
        v <<= 20;
        leftSlope = DivSignLow20(leftSlope, m5c);
    }
    if (m68 != 0) {
        du2 = DivSignLow20(du2, m68);
        dv2 = DivSignLow20(dv2, m68);
        u2 <<= 20;
        v2 <<= 20;
        rightSlope = DivSignLow20(rightSlope, m68);
    }

    BandState b;
    b.count = md0;
    b.row = rowStart;
    b.leftClip = leftClip;
    b.rightClip = rightClip;
    b.top = top;
    b.bottom = bottom;
    b.stride = stride;
    b.leftFixed = leftFixed;
    b.rightFixed = rightFixed;
    b.leftSlope = leftSlope;
    b.rightSlope = rightSlope;
    b.u = u;
    b.v = v;
    b.du = du;
    b.dv = dv;
    b.u2 = u2;
    b.v2 = v2;
    b.du2 = du2;
    b.dv2 = dv2;
    b.stepU = 0;
    b.stepV = 0;
    b.denomAdjust = denomAdjust;
    b.texRows = texRows;
    b.transparent = transparent;
    b.minU = minU;
    b.minV = minV;
    b.maxU = maxU;
    b.maxV = maxV;

    if (md0 != 0) {
        RunBand_49eab0(&b);
    }

    if (m58 != 0) {
        b.du = ma4;
        b.dv = ma0;
        b.u = mac;
        b.v = ma8;
        b.leftSlope = m12c;
    }
    if (m64 != 0) {
        b.du2 = m9c;
        b.dv2 = m98;
        b.u2 = mac;
        b.v2 = ma8;
        b.rightSlope = m124;
    }
    if (m58 != 0) {
        b.du = DivSignLow20(b.du, m58);
        b.dv = DivSignLow20(b.dv, m58);
        b.u <<= 20;
        b.v <<= 20;
        b.leftSlope = DivSignLow20(b.leftSlope, m58);
    }
    if (m64 != 0) {
        b.du2 = DivSignLow20(b.du2, m64);
        b.dv2 = DivSignLow20(b.dv2, m64);
        b.u2 <<= 20;
        b.v2 <<= 20;
        b.rightSlope = DivSignLow20(b.rightSlope, m64);
    }

    if (mcc != 0) {
        b.count = mcc;
        RunBand_49eab0(&b);
    }

    if (mc8 == 0) {
        return 0;
    }

    if (m54 != 0) {
        b.du = m8c;
        b.dv = m88;
        b.u = m94;
        b.v = m90;
        b.leftSlope = m114;
    }
    if (m60 != 0) {
        b.du2 = m84;
        b.dv2 = m80;
        b.u2 = m94;
        b.v2 = m90;
        b.rightSlope = m10c;
    }
    if (m54 != 0) {
        b.du = DivSignLow20(b.du, m54);
        b.dv = DivSignLow20(b.dv, m54);
        b.u <<= 20;
        b.v <<= 20;
        b.leftSlope = DivSignLow20(b.leftSlope, m54);
    }
    if (m60 != 0) {
        b.du2 = DivSignLow20(b.du2, m60);
        b.dv2 = DivSignLow20(b.dv2, m60);
        b.u2 <<= 20;
        b.v2 <<= 20;
        b.rightSlope = DivSignLow20(b.rightSlope, m60);
    }

    b.count = mc8;
    RunBand_49eab0(&b);
    return 0;
}
