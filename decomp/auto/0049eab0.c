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
    uint32_t sign = (v & 0x80000000) ? (~0 << (32 - n)) : 0;
    return (v >> n) | sign;
}

/* divides the low 20 bit shifted out of a signed value, keeping the sign */
static uint32_t DivSignLow20(uint32_t v, uint32_t d) {
    uint32_t low = v << 20;
    int64_t num = (v & 0x80000000)
                    ? ((int64_t)low - 4294967296LL)
                    : (int64_t)low;
    return (uint32_t)(num / (int64_t)(int32_t)d);
}

static uint32_t DivFull20(uint32_t v, uint32_t d) {
    int64_t num = (int64_t)(int32_t)v * 1048576LL;
    return (uint32_t)(num / (int64_t)(int32_t)d);
}

/* everything RunBand needs to walk one horizontal band of the quad */
typedef struct BandState {
    uint32_t rowsLeft;
    uint32_t rowPtr;
    uint32_t clipLeft;
    uint32_t clipRight;
    uint32_t clipTop;
    uint32_t clipBottom;
    uint32_t pitch;
    uint32_t leftX;             /* edge x positions, 20 bits of fraction */
    uint32_t rightX;
    uint32_t leftXStep;         /* per row */
    uint32_t rightXStep;
    uint32_t leftU;             /* texture coordinates at the left edge */
    uint32_t leftV;
    uint32_t leftDu;            /* per row */
    uint32_t leftDv;
    uint32_t rightU;            /* texture coordinates at the right edge */
    uint32_t rightV;
    uint32_t rightDu;           /* per row */
    uint32_t rightDv;
    uint32_t pixelUStep;        /* per pixel across the span */
    uint32_t pixelVStep;
    uint32_t denomAdjust;
    uint32_t textureRows;
    uint32_t transparentColor;
    uint32_t minU;
    uint32_t minV;
    uint32_t maxU;
    uint32_t maxV;
} BandState;

static void RunBand(BandState *band) {
    while (band->rowsLeft != 0) {
        band->leftU -= band->leftDu;
        band->leftV -= band->leftDv;
        band->rightU -= band->rightDu;
        band->rightV -= band->rightDv;

        band->rowPtr += band->pitch;
        band->clipLeft += band->pitch;
        band->clipRight += band->pitch;

        band->leftX -= band->leftXStep;
        band->rightX -= band->rightXStep;

        uint32_t leftXInt = band->leftX & 0xfff00000;
        uint32_t rightXInt = band->rightX & 0xfff00000;
        uint32_t spanWidth = rightXInt - leftXInt;

        if ((int32_t)spanWidth >= 0) {
            uint32_t pixels = Sar32(spanWidth, 20);
            if (pixels != 0) {
                uint32_t dest = band->rowPtr;
                if (dest >= band->clipTop && dest < band->clipBottom) {
                    dest += Sar32(leftXInt, 18);

                    if (pixels > 1) {
                        uint32_t denominator = spanWidth - band->denomAdjust;
                        band->pixelUStep = DivFull20(band->leftU - band->rightU, denominator);
                        band->pixelVStep = DivFull20(band->leftV - band->rightV, denominator);
                    }

                    int fits = 1;
                    uint32_t destEnd = dest + pixels * 4;
                    if (destEnd > band->clipRight) {
                        uint32_t overrun = Sar32(destEnd - band->clipRight, 2);
                        uint32_t unclipped = pixels;
                        pixels -= overrun;
                        if (unclipped <= overrun) fits = 0;
                    }

                    if (fits) {
                        uint32_t u = band->leftU;
                        uint32_t v = band->leftV;

                        while (dest < band->clipLeft) {
                            u -= band->pixelUStep;
                            v -= band->pixelVStep;
                            dest += 4;
                            --pixels;
                            if (pixels == 0) {
                                fits = 0;
                                break;
                            }
                        }

                        if (fits) {
                            for (;;) {
                                uint32_t texelU = Sar32(u, 20);
                                uint32_t texelV = Sar32(v, 20);

                                if (!(texelU < band->minU || texelV < band->minV ||
                                      texelU >= band->maxU || texelV >= band->maxV)) {
                                    uint32_t texRow = Rd32(band->textureRows + texelV * 4);
                                    uint32_t texel = Rd32(texRow + texelU * 4);
                                    if (texel != band->transparentColor) {
                                        Wr32(dest, texel);
                                    }
                                }

                                u -= band->pixelUStep;
                                v -= band->pixelVStep;
                                dest += 4;
                                --pixels;
                                if (pixels == 0) break;
                            }
                        }
                    }
                }
            }
        }

        --band->rowsLeft;
    }
}

/* rasterizes a clipped textured quad span, skipping the transparent color */
GAME_FN(0x49eab0, THISCALL, uint32_t, Canvas_DrawQuadKeyed,
        (uint32_t self, uint32_t context, uint32_t uv, uint32_t points,
         uint32_t clipRect, uint32_t flag)) {
    if (clipRect == 0) {
        clipRect = CALL(Canvas_GetBounds, self);
    }

    /* sort the four corners by y, so the quad splits into three horizontal bands */
    SortRec order[4];
    for (uint32_t i = 0; i < 4; ++i) {
        order[i].idx = i;
        order[i].x = Rd32(points + i * 8);
        order[i].y = Rd32(points + i * 8 + 4);
    }
    CALL(Qsort_Sort, (uint32_t)(uintptr_t)order, 4, 0xc, AT_CmpRec_Compare);

    uint32_t topIdx = order[0].idx, topX = order[0].x, topY = order[0].y;
    uint32_t midIdx = order[1].idx, midX = order[1].x, midY = order[1].y;
    uint32_t lowIdx = order[2].idx, lowX = order[2].x, lowY = order[2].y;
    uint32_t bottomY = order[3].y;

    uint32_t topHeight = midY - topY;
    uint32_t midHeight = lowY - midY;
    uint32_t bottomHeight = bottomY - lowY;

    /* the table says which two corners hang from the topmost one */
    uint32_t ofs = (topIdx + topIdx * 2) << 2;
    uint32_t cornerA = Rd32(ADDR(Canvas_QuadKeyedCornerA) + ofs);
    uint32_t cornerB = Rd32(ADDR(Canvas_QuadKeyedCornerB) + ofs);

    uint32_t startX = Rd32(points + topIdx * 8);
    uint32_t startY = Rd32(points + topIdx * 8 + 4);

    uint32_t cross1 = (Rd32(points + cornerB * 8 + 4) - startY) * (Rd32(points + cornerA * 8) - startX);
    uint32_t cross2 = (Rd32(points + cornerA * 8 + 4) - startY) * (Rd32(points + cornerB * 8) - startX);
    uint32_t cross = cross2 - cross1;

    uint32_t leftIdx, rightIdx;
    if ((int32_t)cross < 0) {
        rightIdx = cornerA;
        leftIdx = cornerB;
    } else {
        rightIdx = cornerB;
        leftIdx = cornerA;
    }

    uint32_t cornerC = Rd32(ADDR(Canvas_QuadKeyedCornerD) + ofs);

    uint32_t leftEndY = Rd32(points + leftIdx * 8 + 4);
    uint32_t rightEndY = Rd32(points + rightIdx * 8 + 4);
    uint32_t leftEndX = Rd32(points + leftIdx * 8);
    uint32_t rightEndX = Rd32(points + rightIdx * 8);

    uint32_t topU = Rd32(uv + topIdx * 8);
    uint32_t topV = Rd32(uv + topIdx * 8 + 4);
    uint32_t leftU0 = Rd32(uv + leftIdx * 8);
    uint32_t leftV0 = Rd32(uv + leftIdx * 8 + 4);
    uint32_t rightU0 = Rd32(uv + rightIdx * 8);
    uint32_t rightV0 = Rd32(uv + rightIdx * 8 + 4);

    uint32_t leftDu = topU - leftU0;
    uint32_t leftDv = topV - leftV0;
    uint32_t rightDu = topU - rightU0;
    uint32_t rightDv = topV - rightV0;

    /* the top band runs from the top corner down to both side corners */
    uint32_t leftDenom = leftEndY - topY;
    uint32_t rightDenom = rightEndY - topY;
    uint32_t leftXStep = topX - leftEndX;
    uint32_t rightXStep = topX - rightEndX;

    /* the middle band: an edge that ends at the second corner is replaced by one
     * towards the last corner, the other carries over. 0 means it carries over */
    uint32_t midLeftDenom = 0, midRightDenom = 0;
    uint32_t midRightXStep = 0, midRightDu = 0, midRightDv = 0, midLeftXStep = 0;
    uint32_t midLeftDu = 0, midLeftDv = 0, midU = 0, midV = 0;

    /* the bottom band */
    uint32_t bottomLeftDenom = 0, bottomRightDenom = 0;
    uint32_t bottomLeftXStep = 0, bottomRightXStep = 0;
    uint32_t lowU = 0, lowV = 0, bottomRightDu = 0, bottomRightDv = 0, bottomLeftDu = 0, bottomLeftDv = 0;

    if (midIdx == leftIdx) {
        uint32_t thirdY = Rd32(points + cornerC * 8 + 4);
        uint32_t thirdX = Rd32(points + cornerC * 8);
        uint32_t thirdU = Rd32(uv + cornerC * 8);
        uint32_t thirdV = Rd32(uv + cornerC * 8 + 4);

        midLeftDenom = thirdY - midY;
        midLeftXStep = midX - thirdX;
        midV = leftV0;
        midU = leftU0;
        midLeftDu = leftU0 - thirdU;
        midLeftDv = leftV0 - thirdV;

        if (lowIdx == rightIdx) {
            bottomLeftDenom = 0;
            bottomRightDenom = thirdY - lowY;
            bottomLeftXStep = 0;
            bottomRightXStep = lowX - thirdX;
            lowU = rightU0;
            lowV = rightV0;
            bottomRightDu = rightU0 - thirdU;
            bottomRightDv = rightV0 - thirdV;
            bottomLeftDu = 0;
            bottomLeftDv = 0;
        } else {
            bottomLeftDenom = rightEndY - lowY;
            bottomRightDenom = 0;
            bottomLeftXStep = lowX - rightEndX;
            bottomRightXStep = 0;
            lowU = thirdU;
            lowV = thirdV;
            bottomRightDu = 0;
            bottomRightDv = 0;
            bottomLeftDu = thirdU - rightU0;
            bottomLeftDv = thirdV - rightV0;
        }
    } else if (midIdx == rightIdx) {
        uint32_t thirdY = Rd32(points + cornerC * 8 + 4);
        uint32_t thirdX = Rd32(points + cornerC * 8);
        uint32_t thirdU = Rd32(uv + cornerC * 8);
        uint32_t thirdV = Rd32(uv + cornerC * 8 + 4);

        midRightDenom = thirdY - midY;
        midRightXStep = midX - thirdX;
        midV = rightV0;
        midU = rightU0;
        midRightDu = rightU0 - thirdU;
        midRightDv = rightV0 - thirdV;

        if (lowIdx == leftIdx) {
            bottomLeftDenom = thirdY - lowY;
            bottomRightDenom = 0;
            bottomLeftXStep = lowX - thirdX;
            bottomRightXStep = 0;
            lowU = leftU0;
            lowV = leftV0;
            bottomRightDu = 0;
            bottomRightDv = 0;
            bottomLeftDu = leftU0 - thirdU;
            bottomLeftDv = leftV0 - thirdV;
        } else {
            bottomLeftDenom = 0;
            bottomRightDenom = leftEndY - lowY;
            bottomLeftXStep = 0;
            bottomRightXStep = lowX - leftEndX;
            lowU = thirdU;
            lowV = thirdV;
            bottomRightDu = thirdU - leftU0;
            bottomRightDv = thirdV - leftV0;
            bottomLeftDu = 0;
            bottomLeftDv = 0;
        }
    } else {
        return 0;
    }

    uint32_t texture = Rd32(context + 8);
    uint32_t pitch = Rd32(self + 0x28);
    uint32_t pixels = Rd32(self + 8);

    uint32_t rowStart = (topY - 1) * pitch + pixels;
    uint32_t textureRows = Rd32(texture + 0x20);
    uint32_t transparentColor = Rd32(texture + 0x50);

    uint32_t clipL = Rd32(clipRect);
    uint32_t clipT = Rd32(clipRect + 4);
    uint32_t clipR = Rd32(clipRect + 8);
    uint32_t clipB = Rd32(clipRect + 0xc);

    uint32_t clipTopRow = clipT * pitch + pixels;
    uint32_t clipBottomRow = clipB * pitch + pixels;
    uint32_t clipLeftPtr = rowStart + clipL * 4;
    uint32_t clipRightPtr = rowStart + clipR * 4;

    uint32_t minU = Rd32(texture + 0xc);
    uint32_t minV = Rd32(texture + 0x10);
    uint32_t maxU = Rd32(texture + 0x14);
    uint32_t maxV = Rd32(texture + 0x18);

    /* with the flag the span denominator loses its last texel column */
    uint32_t denomAdjust = ((flag & 0xff) != 0) ? 0 : 0x100000;

    uint32_t leftFixed, rightFixed;
    if (topHeight != 0) {
        leftFixed = topX;
        rightFixed = topX;
    } else {
        leftFixed = topX;
        rightFixed = topX - rightXStep;
    }
    leftFixed <<= 20;
    rightFixed <<= 20;

    uint32_t leftU = topU;
    uint32_t leftV = topV;
    uint32_t rightU = topU;
    uint32_t rightV = topV;

    if (leftDenom != 0) {
        leftDu = DivSignLow20(leftDu, leftDenom);
        leftDv = DivSignLow20(leftDv, leftDenom);
        leftU <<= 20;
        leftV <<= 20;
        leftXStep = DivSignLow20(leftXStep, leftDenom);
    }
    if (rightDenom != 0) {
        rightDu = DivSignLow20(rightDu, rightDenom);
        rightDv = DivSignLow20(rightDv, rightDenom);
        rightU <<= 20;
        rightV <<= 20;
        rightXStep = DivSignLow20(rightXStep, rightDenom);
    }

    BandState band;
    band.rowsLeft = topHeight;
    band.rowPtr = rowStart;
    band.clipLeft = clipLeftPtr;
    band.clipRight = clipRightPtr;
    band.clipTop = clipTopRow;
    band.clipBottom = clipBottomRow;
    band.pitch = pitch;
    band.leftX = leftFixed;
    band.rightX = rightFixed;
    band.leftXStep = leftXStep;
    band.rightXStep = rightXStep;
    band.leftU = leftU;
    band.leftV = leftV;
    band.leftDu = leftDu;
    band.leftDv = leftDv;
    band.rightU = rightU;
    band.rightV = rightV;
    band.rightDu = rightDu;
    band.rightDv = rightDv;
    band.pixelUStep = 0;
    band.pixelVStep = 0;
    band.denomAdjust = denomAdjust;
    band.textureRows = textureRows;
    band.transparentColor = transparentColor;
    band.minU = minU;
    band.minV = minV;
    band.maxU = maxU;
    band.maxV = maxV;

    if (topHeight != 0) {
        RunBand(&band);
    }

    if (midLeftDenom != 0) {
        band.leftDu = midLeftDu;
        band.leftDv = midLeftDv;
        band.leftU = midU;
        band.leftV = midV;
        band.leftXStep = midLeftXStep;
    }
    if (midRightDenom != 0) {
        band.rightDu = midRightDu;
        band.rightDv = midRightDv;
        band.rightU = midU;
        band.rightV = midV;
        band.rightXStep = midRightXStep;
    }
    if (midLeftDenom != 0) {
        band.leftDu = DivSignLow20(band.leftDu, midLeftDenom);
        band.leftDv = DivSignLow20(band.leftDv, midLeftDenom);
        band.leftU <<= 20;
        band.leftV <<= 20;
        band.leftXStep = DivSignLow20(band.leftXStep, midLeftDenom);
    }
    if (midRightDenom != 0) {
        band.rightDu = DivSignLow20(band.rightDu, midRightDenom);
        band.rightDv = DivSignLow20(band.rightDv, midRightDenom);
        band.rightU <<= 20;
        band.rightV <<= 20;
        band.rightXStep = DivSignLow20(band.rightXStep, midRightDenom);
    }

    if (midHeight != 0) {
        band.rowsLeft = midHeight;
        RunBand(&band);
    }

    if (bottomHeight == 0) {
        return 0;
    }

    if (bottomLeftDenom != 0) {
        band.leftDu = bottomLeftDu;
        band.leftDv = bottomLeftDv;
        band.leftU = lowU;
        band.leftV = lowV;
        band.leftXStep = bottomLeftXStep;
    }
    if (bottomRightDenom != 0) {
        band.rightDu = bottomRightDu;
        band.rightDv = bottomRightDv;
        band.rightU = lowU;
        band.rightV = lowV;
        band.rightXStep = bottomRightXStep;
    }
    if (bottomLeftDenom != 0) {
        band.leftDu = DivSignLow20(band.leftDu, bottomLeftDenom);
        band.leftDv = DivSignLow20(band.leftDv, bottomLeftDenom);
        band.leftU <<= 20;
        band.leftV <<= 20;
        band.leftXStep = DivSignLow20(band.leftXStep, bottomLeftDenom);
    }
    if (bottomRightDenom != 0) {
        band.rightDu = DivSignLow20(band.rightDu, bottomRightDenom);
        band.rightDv = DivSignLow20(band.rightDv, bottomRightDenom);
        band.rightU <<= 20;
        band.rightV <<= 20;
        band.rightXStep = DivSignLow20(band.rightXStep, bottomRightDenom);
    }

    band.rowsLeft = bottomHeight;
    RunBand(&band);
    return 0;
}
