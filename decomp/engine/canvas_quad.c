/* Textured quads, rotation and scaling */
#include "../types/canvas.h"
#include "../types/image_list.h"
#include "../pictures.h"
#include "../types/surface.h"

/* builds an 8-dword block from the rect (right and bottom decremented) and forwards it to Canvas_DrawQuadKeyed */
GAME_FN(0x49e9b0, THISCALL, uint32_t, Canvas_DrawRectToQuadKeyed, (uint32_t self, uint32_t ctx, uint32_t rect, uint32_t pos, uint32_t params)) {
    int32_t quad[8];

    if (rect == 0) {
        rect = CALL(Canvas_GetBounds, FIELD(uint32_t, ctx, 8));
    }
    int32_t *src = (int32_t *)rect;

    quad[0] = src[0];
    quad[1] = src[1];
    quad[2] = src[2] - 1;
    quad[3] = src[1];
    quad[4] = src[0];
    quad[5] = src[3] - 1;
    quad[6] = src[2] - 1;
    quad[7] = src[3] - 1;

    return CALL(Canvas_DrawQuadKeyed, self, ctx, (uint32_t)(uintptr_t)quad, pos, params, 0);
}

/* Builds an eight-word modified copy of a four-word source block and passes it to Canvas_DrawQuadKeyed */
GAME_FN(0x49ea30, THISCALL, uint32_t, Canvas_DrawQuadToRectKeyed, (uint32_t self, uint32_t arg_ctx, uint32_t arg_uv, uint32_t *src_rect, uint32_t arg_params)) {
    uint32_t quad[8];

    if (src_rect == NULL) {
        src_rect = (uint32_t *)CALL(Canvas_GetBounds, self);
    }

    quad[0] = src_rect[0];
    quad[1] = src_rect[1];
    quad[2] = src_rect[2] - 1u;
    quad[3] = src_rect[1];
    quad[4] = src_rect[0];
    quad[5] = src_rect[3] - 1u;
    quad[6] = src_rect[2] - 1u;
    quad[7] = src_rect[3] - 1u;

    return CALL(Canvas_DrawQuadKeyed, self, arg_ctx, arg_uv, (uint32_t)quad, arg_params, 1u);
}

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

/* compares two records by field 0x08, falling back to field 0x04 when equal */
typedef struct CmpRec CmpRec;

struct CmpRec {
    uint32_t unknown; /* 0x00 */
    int32_t key1;     /* 0x04 */
    int32_t key2;     /* 0x08 */
};
_Static_assert(offsetof(CmpRec, key1) == 4 && offsetof(CmpRec, key2) == 8, "CmpRec");

GAME_FN(0x49f660, CDECLCALL, int32_t, CmpRec_Compare, (CmpRec *a, CmpRec *b)) {
    int32_t diff = (int32_t)((uint32_t)a->key2 - (uint32_t)b->key2);
    if (diff == 0) {
        diff = (int32_t)((uint32_t)a->key1 - (uint32_t)b->key1);
    }
    return diff;
}

/* draws with the source's bounds rectangle turned into the four texture corners */
GAME_FN(0x49f680, THISCALL, uint32_t, Canvas_DrawRectToQuad, (void *self, CanvasRef *dest, uint32_t *rect, int *at, int *clip)) {
    if (rect == NULL) {
        rect = (uint32_t *)CALL(Canvas_GetBounds, dest->canvas);
    }
    uint32_t uv[8] = {
        rect[0], rect[1],
        rect[2], rect[1],
        rect[0], rect[3],
        rect[2], rect[3],
    };
    return CALL(Canvas_DrawQuad, self, dest, uv, at, clip, 0);
}

/* Expands four rect dwords into an eight-dword stack block and forwards it to Canvas_DrawQuad. */
GAME_FN(0x49f700, THISCALL, uint32_t, Canvas_DrawQuadToRect, (void *self, uint8_t *src, int *uv, const uint32_t *rect, int *clip)) {
    uint32_t left = rect[0];
    uint32_t top = rect[1];
    uint32_t right = rect[2];
    uint32_t bottom = rect[3];

    volatile uint32_t *points = (volatile uint32_t *)((uint8_t *)guest_frame() + 8);
    points[5] = bottom;
    points[7] = bottom;
    points[0] = left;
    points[4] = left;
    points[1] = top;
    points[2] = right;
    points[3] = top;
    points[6] = right;

    return CALL(Canvas_DrawQuad, self, src, uv, (int *)points, clip, 1);
}

/* one side of the shape, going down: where it is and where in the texture, all times 2^20, and the steps per line */
typedef struct { int x, dx, u, du, v, dv; } EdgeWalker;

/* v << 20 divided by the lines it takes, with the original's high half (only the sign of v) */
static inline int edge_per_line(int v, int lines)
{
    int64_t big = (uint64_t)(uint32_t)(v >> 31) << 32 | (uint32_t)((uint32_t)v << 20);
    return (int)(int64_t)((x87)big / lines);
}

static void edge_scale(EdgeWalker *e, int lines)
{
    if (!lines) return;
    e->du = edge_per_line(e->du, lines);
    e->dv = edge_per_line(e->dv, lines);
    e->u <<= 20;
    e->v <<= 20;
    e->dx = edge_per_line(e->dx, lines);
}

static void edge_turn(EdgeWalker *e, int lines, EdgeWalker to)
{
    if (!lines) return;
    to.x = e->x;
    *e = to;
    edge_scale(e, lines);
}

/* draws a four-cornered piece of a picture, stretched to the corners given, line by line */
GAME_FN(0x49f760, THISCALL, uint32_t, Canvas_DrawQuad,
        (Canvas *self, CanvasRef *src, int *uv, int *at, int *clip, uint32_t exact))
{
    if (!clip) clip = &self->clip_left;
    struct { int i, x, y; } c[4];
    for (int i = 0; i < 4; i++) {
        c[i].i = i;
        c[i].x = at[i * 2];
        c[i].y = at[i * 2 + 1];
    }
    CALL(Qsort_Sort, c, 4, 12, AT_CmpRec_Compare);
    int first = c[0].i, x0 = c[0].x, y0 = c[0].y, y1 = c[1].y, y2 = c[2].y;
    int dy1 = y1 - y0, dy2 = y2 - y1, dy3 = c[3].y - y2;

    /* the two corners next to the top one, and the one across */
    int a = GAME_VAR(int, ADDR(Canvas_QuadCornerA) + first * 12), b = GAME_VAR(int, ADDR(Canvas_QuadCornerB) + first * 12), d = GAME_VAR(int, ADDR(Canvas_QuadCornerD) + first * 12);
    int turn = (at[a * 2 + 1] - at[first * 2 + 1]) * (at[b * 2] - at[first * 2])
             - (at[b * 2 + 1] - at[first * 2 + 1]) * (at[a * 2] - at[first * 2]);
    int l = turn < 0 ? b : a, r = turn < 0 ? a : b;

    int u0 = uv[first * 2], v0 = uv[first * 2 + 1];
    int ul = uv[l * 2], vl = uv[l * 2 + 1], ur = uv[r * 2], vr = uv[r * 2 + 1];
    EdgeWalker left = { x0, x0 - at[l * 2], u0, u0 - ul, v0, v0 - vl };
    EdgeWalker right = { x0, x0 - at[r * 2], u0, u0 - ur, v0, v0 - vr };
    int lines_left = at[l * 2 + 1] - y0, lines_right = at[r * 2 + 1] - y0;

    int mid = c[1].i;
    if (mid != l && mid != r) return 0;
    int xd = at[d * 2], yd = at[d * 2 + 1], ud = uv[d * 2], vd = uv[d * 2 + 1];
    int left2 = 0, right2 = 0, left3 = 0, right3 = 0;
    EdgeWalker to2, to3;
    if (mid == l) {
        left2 = yd - y1;
        to2 = (EdgeWalker){ 0, c[1].x - xd, ul, ul - ud, vl, vl - vd };
        if (c[2].i == r) {
            right3 = yd - y2;
            to3 = (EdgeWalker){ 0, c[2].x - xd, ur, ur - ud, vr, vr - vd };
        } else {
            left3 = at[r * 2 + 1] - y2;
            to3 = (EdgeWalker){ 0, c[2].x - at[r * 2], ud, ud - ur, vd, vd - vr };
        }
    } else {
        right2 = yd - y1;
        to2 = (EdgeWalker){ 0, c[1].x - xd, ur, ur - ud, vr, vr - vd };
        if (c[2].i == l) {
            left3 = yd - y2;
            to3 = (EdgeWalker){ 0, c[2].x - xd, ul, ul - ud, vl, vl - vd };
        } else {
            right3 = at[l * 2 + 1] - y2;
            to3 = (EdgeWalker){ 0, c[2].x - at[l * 2], ud, ud - ul, vd, vd - vl };
        }
    }

    Canvas *image = src->canvas;
    int pitch = self->pitch;
    uint32_t bits = (uint32_t)self->pixels;
    uint32_t **rows = image->rows.data;
    uint32_t top = clip[1] * pitch + bits, bottom = clip[3] * pitch + bits, row = (y0 - 1) * pitch + bits;
    uint32_t from = row + clip[0] * 4, to = row + clip[2] * 4;
    uint32_t umin = image->clip_left, vmin = image->clip_top;
    uint32_t umax = image->clip_right, vmax = image->clip_bottom;
    int less = (uint8_t)exact ? 0 : 0x100000;

    if (!dy1) right.x -= right.dx;
    left.x <<= 20;
    right.x <<= 20;
    edge_scale(&left, lines_left);
    edge_scale(&right, lines_right);

    int du = 0, dv = 0;
    for (int band = 0; band < 3; band++) {
        int lines = band == 0 ? dy1 : band == 1 ? dy2 : dy3;
        if (band == 1) {
            edge_turn(&left, left2, to2);
            edge_turn(&right, right2, to2);
        } else if (band == 2) {
            if (!lines) break;
            edge_turn(&left, left3, to3);
            edge_turn(&right, right3, to3);
        }
        if (!lines) continue;
        do {
            left.u -= left.du;
            left.v -= left.dv;
            right.u -= right.du;
            right.v -= right.dv;
            row += pitch;
            from += pitch;
            to += pitch;
            left.x -= left.dx;
            right.x -= right.dx;
            int start = left.x & 0xfff00000, width = (right.x & 0xfff00000) - start, n = width >> 20;
            if (width < 0 || !n || row < top || row >= bottom) continue;
            uint32_t p = row + (start >> 18);
            if (n > 1) {
                du = (int)(int64_t)((x87)(left.u - right.u) * 0x100000 / (width - less));
                dv = (int)(int64_t)((x87)(left.v - right.v) * 0x100000 / (width - less));
            }
            uint32_t end = p + n * 4;
            if (end > to) {
                uint32_t cut = (int)(end - to) >> 2;
                if ((uint32_t)n <= cut) continue;
                n -= cut;
            }
            int u = left.u, v = left.v;
            for (; n && p < from; n--, p += 4) {
                u -= du;
                v -= dv;
            }
            for (; n; n--, p += 4) {
                uint32_t tu = u >> 20, tv = v >> 20;
                if (tu >= umin && tv >= vmin && tu < umax && tv < vmax) *(uint32_t *)p = rows[tv][tu];
                u -= du;
                v -= dv;
            }
        } while (--lines);
    }
    return 0;
}

static uint32_t asr1(uint32_t value) {
    return (value >> 1) | (value & 0x80000000u);
}

static uint32_t asr16(uint32_t value) {
    return (value >> 16) | ((value & 0x80000000u) ? 0xffff0000u : 0u);
}

/* words of the frame: the size, this, the four corners, then the arguments (some are reused) */
enum {
    WIDTH = 4, HEIGHT, SELF,
    SOURCE = 16, RECT, X_SINE, Y, ANGLE, SCALE_COSINE, MODE_LEFT, LAST,
};

/* Draws source scaled and turned around an anchor picked by mode (a corner, the middle). */
GAME_FN(0x4a02f0, THISCALL, uint32_t, Canvas_DrawRotatedKeyed,
        (uint32_t self, uint32_t a_source, uint32_t a_rect, uint32_t a_x, uint32_t a_y, uint32_t a_angle,
         uint32_t a_scale, uint32_t a_mode, uint32_t a_last)) {
    uint32_t *slot = (uint32_t *)guest_frame();
    uint32_t *corners = slot + 7;   /* x, y of each, going round from the top left */
    uint32_t rect = slot[RECT];
    uint32_t width;

    slot[SELF] = self;
    uint32_t source = slot[SOURCE];

    if (rect == 0) {
        VCALL(source, SURFACE_GET_SIZE, (uint32_t)&slot[WIDTH], (uint32_t)&slot[HEIGHT]);
        width = slot[WIDTH];
    } else {
        uint32_t far_x = FIELD(uint32_t, rect, 0x08);
        uint32_t left = FIELD(uint32_t, rect, 0x00);
        uint32_t far_y = FIELD(uint32_t, rect, 0x0c);
        uint32_t top = FIELD(uint32_t, rect, 0x04);
        uint32_t height = far_y - top;
        width = far_x - left;
        slot[WIDTH] = width;
        slot[HEIGHT] = height;
    }

    {
        uint32_t scale = slot[SCALE_COSINE];
        uint32_t scaled_width = WIN32(MulDiv, width, scale, 0x10000);
        uint32_t height = slot[HEIGHT];
        uint32_t scaled_height = WIN32(MulDiv, height, scale, 0x10000);
        uint32_t mode = slot[MODE_LEFT];
        uint32_t pivot_x;
        uint32_t pivot_y;

        switch (mode) {
        case 0:
            pivot_x = 0;
            pivot_y = 0;
            break;
        case 1:
            pivot_x = scaled_width;
            pivot_y = 0;
            break;
        case 2:
            pivot_x = 0;
            pivot_y = scaled_height;
            break;
        case 3:
            pivot_x = scaled_width;
            pivot_y = scaled_height;
            break;
        case 4:
            pivot_x = asr1(scaled_width);
            pivot_y = asr1(scaled_height);
            break;
        default:
            pivot_x = slot[RECT];
            pivot_y = slot[RECT];
            break;
        }

        {
            uint32_t y = slot[Y];
            uint32_t x = slot[X_SINE];
            uint32_t bottom = scaled_height + y;
            uint32_t center_x = pivot_x + x;
            uint32_t right;
            uint32_t center_y;
            uint8_t ready;

            corners[0] = x;
            right = scaled_width + x;
            corners[4] = x;

            ready = Canvas_CosinesBReady;
            corners[5] = bottom;
            corners[7] = bottom;
            center_y = pivot_y + y;
            corners[1] = y;
            corners[2] = right;
            corners[3] = y;
            corners[6] = right;

            if ((ready & 1u) == 0) {
                Canvas_CosinesBReady = (uint8_t)(ready | 1u);
                CALL(Cosines_Init, 0x5f3532);
                CALL(Exit_Register, AT_Canvas_DoNothing1);
            }

            {
                uint32_t angle = slot[ANGLE];
                uint32_t sine_at;
                uint32_t cosine_at;
                uint32_t sine;
                uint32_t cosine;

                slot[MODE_LEFT] = 4;
                angle = 0u - angle;
                sine_at = (angle - 0x80u) & 0x1ffu;
                cosine_at = angle & 0x1ffu;
                sine = ((uint32_t *)&GAME_VAR(uint32_t, ADDR(Math_Cosines)))[sine_at];
                cosine = ((uint32_t *)&GAME_VAR(uint32_t, ADDR(Math_Cosines)))[cosine_at];
                slot[X_SINE] = sine;
                slot[SCALE_COSINE] = cosine;

                {
                    uint32_t *corner = &corners[1];
                    uint32_t sine_now = slot[X_SINE];

                    for (;;) {
                        uint32_t dx = corner[-1];
                        uint32_t dy = corner[0];
                        uint32_t cosine_now = slot[SCALE_COSINE];
                        uint32_t turned_x;
                        uint32_t sine_next;
                        uint32_t turned_y;
                        uint32_t left_to_turn;

                        dx -= center_x;
                        dy -= center_y;

                        turned_x = cosine_now * dx - sine_now * dy;
                        sine_next = slot[X_SINE];
                        turned_x = asr16(turned_x);
                        turned_x += center_x;
                        corner[-1] = turned_x;

                        turned_y = cosine_now * dy;
                        corner += 2;
                        turned_y += sine_next * dx;
                        left_to_turn = slot[MODE_LEFT];
                        turned_y = asr16(turned_y);
                        turned_y += center_y;
                        left_to_turn--;
                        corner[-2] = turned_y;
                        slot[MODE_LEFT] = left_to_turn;
                        sine_now = sine_next;
                        if (left_to_turn == 0) {
                            break;
                        }
                    }
                }

                {
                    uint32_t last = slot[LAST];
                    uint32_t canvas = slot[SELF];
                    uint32_t vtbl = FIELD(uint32_t, (void *)(uintptr_t)canvas, 0);
                    uint32_t fn = FIELD(uint32_t, (void *)(uintptr_t)vtbl, 0xa0);
                    uint32_t part = slot[RECT];
                    uint32_t from = slot[SOURCE];

                    return CALL_THIS(fn, canvas, from, part, corners, last);
                }
            }
        }
    }
}

/* does nothing */
GAME_FN(0x4a04b0, CDECLCALL, void, Canvas_DoNothing1, (void)) {}

/* Scales and rotates a rectangle's four corners around an anchor, then passes them to the object's render method. */
GAME_FN(0x4a04c0, THISCALL, uint32_t, Canvas_DrawRotated,
        (void *self, void *surface, uint32_t *rect, uint32_t x, uint32_t y,
         uint32_t angle, uint32_t scale, uint32_t anchor, uint32_t extra)) {
    uint32_t width, height;

    if (rect == NULL) {
        (void)VCALL(surface, 0x38, &width, &height);
    } else {
        width = rect[2] - rect[0];
        height = rect[3] - rect[1];
    }

    uint32_t scaledWidth = WIN32(MulDiv, width, scale, 0x10000);
    uint32_t scaledHeight = WIN32(MulDiv, height, scale, 0x10000);

    uint32_t offsetX, offsetY;
    switch (anchor) {
    case 0:
        offsetX = 0;
        offsetY = 0;
        break;
    case 1:
        offsetX = scaledWidth;
        offsetY = 0;
        break;
    case 2:
        offsetX = 0;
        offsetY = scaledHeight;
        break;
    case 3:
        offsetX = scaledWidth;
        offsetY = scaledHeight;
        break;
    case 4:
        offsetX = (uint32_t)((int32_t)scaledWidth >> 1);
        offsetY = (uint32_t)((int32_t)scaledHeight >> 1);
        break;
    default:
        offsetX = (uint32_t)rect;
        offsetY = (uint32_t)rect;
        break;
    }

    uint32_t bottom = y + scaledHeight;
    uint32_t right = x + scaledWidth;
    uint32_t centerX = x + offsetX;
    uint32_t centerY = y + offsetY;
    uint32_t corners[8] = { x, y, right, y, x, bottom, right, bottom };

    uint8_t ready = Canvas_CosinesAReady;
    if (!(ready & 1)) {
        Canvas_CosinesAReady = ready | 1;
        CALL(Cosines_Init, 0x5f3530u);
        CALL(Exit_Register, AT_Canvas_DoNothing2);
    }

    const int32_t *cosines = Math_Cosines;
    uint32_t negAngle = -angle;
    uint32_t sine = cosines[(negAngle - 0x80) & 0x1ff];
    uint32_t cosine = cosines[negAngle & 0x1ff];

    for (int i = 0; i < 4; i++) {
        uint32_t dx = corners[2 * i] - centerX;
        uint32_t dy = corners[2 * i + 1] - centerY;
        uint32_t turnedX = cosine * dx - sine * dy;
        uint32_t turnedY = cosine * dy + sine * dx;
        corners[2 * i] = (uint32_t)((int32_t)turnedX >> 16) + centerX;
        corners[2 * i + 1] = (uint32_t)((int32_t)turnedY >> 16) + centerY;
    }

    return VCALL(self, 0xac, surface, rect, corners, extra);
}

/* does nothing */
GAME_FN(0x4a0680, CDECLCALL, void, Canvas_DoNothing2, (void)) {}

/* deletes the canvas it owns through its virtual destructor */
GAME_FN(0x4a0690, THISCALL, void, OwnedPtr_DeleteCanvas, (OwnedPtr *self)) {
    if (self->owns) {
        void *canvas = self->ptr;
        if (canvas) {
            VCALL(canvas, CANVAS_DELETE, 1);
        }
    }
}

/* deletes the picture it owns through vtable slot 0x18 */
GAME_FN(0x4a06b0, THISCALL, void, OwnedPtr_DeletePicture, (OwnedPtr *self)) {
    if (self->owns) {
        void *picture = self->ptr;
        if (picture) {
            VCALL(picture, 0x18, 1);
        }
    }
}

/* destructor for an owned row array: frees the rows when it owns them, and itself when asked */
GAME_FN(0x4a06d0, THISCALL, uint32_t, OwnedArray_DeleteRows, (OwnedArray *self, uint32_t flags)) {
    void *rows = self->data;

    self->vtbl = ADDR(OwnedArray_RowsVtable);

    if (rows != NULL && self->owns != 0) {
        CALL(Mem_Free, rows);
        self->owns = 0;
    }

    self->data = NULL;

    if (flags & 1) {
        CALL(Mem_Free, self);
    }

    return (uint32_t)self;
}

GAME_EMPTY_INIT(0x4a0720, Canvas_StaticInit5)
