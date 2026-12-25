#include "../decomp.h"

static uint32_t Load32_49a8a0(uint32_t addr) {
    return FIELD(uint32_t, (uint8_t *)(uintptr_t)addr, 0);
}

static void Store32_49a8a0(uint32_t addr, uint32_t val) {
    FIELD(uint32_t, (uint8_t *)(uintptr_t)addr, 0) = val;
}

static uint32_t Ror8Mask_49a8a0(uint32_t x) {
    return ((x >> 8) | (x << 24)) & 0xff0000ffu;
}

/* combines a source word and a destination word using two pre-multiplied color words */
static uint32_t BlendPixel_49a8a0(uint32_t src, uint32_t dest, uint32_t c2a, uint32_t c2b, uint32_t c1a) {
    uint32_t A = Ror8Mask_49a8a0(src);
    uint64_t p = (uint64_t)A * (uint64_t)c2a;
    uint32_t R1 = (((uint32_t)p) & 0xff00u) | ((uint32_t)(p >> 32) >> 24);

    uint32_t G = ((src & 0xff0000u) >> 16) | ((dest & 0xff0000u) << 8);
    uint64_t p2 = (uint64_t)G * (uint64_t)c2b;
    uint32_t lo2 = (uint32_t)p2;
    uint32_t hi2 = (uint32_t)(p2 >> 32);
    uint32_t V1 = ((lo2 & 0xff00u) << 8) | R1;
    uint32_t carry2 = (hi2 & 0xff000000u) >> 8;

    uint32_t D = Ror8Mask_49a8a0(dest);
    uint64_t p3 = (uint64_t)D * (uint64_t)c1a;
    uint32_t R2 = (((uint32_t)p3) & 0xff00u) | ((uint32_t)(p3 >> 32) >> 24);
    uint32_t V2 = R2 | carry2;

    uint32_t t = (((V2 & V1) << 1) + ((V2 ^ V1) & 0xfefefeu)) & 0x1010100u;
    uint32_t X = (t >> 8) + 0x7f7f7fu;
    X ^= 0x7f7f7fu;
    return ((V1 + V2) - X) | X;
}

/* scaled/color-blended blit from a source surface struct into this object's destination buffer */
GAME_FN(0x49a8a0, THISCALL, uint32_t, BlitBlend_49a8a0,
        (void *self, uint32_t p1, uint32_t p2, uint32_t p3, uint32_t p4, uint32_t p5, uint32_t p6,
         uint32_t p7, uint32_t p8))
{
    uint32_t S = FIELD(uint32_t, (uint8_t *)p1, 8);
    if (CALL(Rect_UpdateClipped, self, p1, p2, p3, p6, p7, p8) != 0) {
        return 0;
    }

    uint32_t rowCount = FIELD(uint32_t, self, 0x84) - FIELD(uint32_t, self, 0x7c);
    uint32_t colCount = FIELD(uint32_t, self, 0x80) - FIELD(uint32_t, self, 0x78);
    uint32_t stride = FIELD(uint32_t, self, 0x28) - (colCount << 2);
    uint32_t iVar1 = FIELD(uint32_t, (uint8_t *)S, 0x28);
    uint32_t iVar8 = FIELD(uint32_t, self, 0x70);
    uint32_t srcBase = FIELD(uint32_t, self, 0x6c) * iVar1 + (iVar8 << 2)
                       + FIELD(uint32_t, (uint8_t *)S, 0x8);
    uint32_t destBase = FIELD(uint32_t, self, 0x28) * FIELD(uint32_t, self, 0x7c)
                        + (FIELD(uint32_t, self, 0x78) << 2)
                        + FIELD(uint32_t, self, 0x8);

    uint32_t color1 = p4;
    uint32_t color2 = p5;
    uint32_t c2a = Ror8Mask_49a8a0(color2);
    uint32_t c2b = ((color2 & 0xff0000u) >> 16) | ((color1 & 0xff0000u) << 8);
    uint32_t c1a = Ror8Mask_49a8a0(color1);

    if (FIELD(uint8_t, self, 0x89) == 1) {
        uint32_t iVar2 = FIELD(uint32_t, self, 0x68);
        uint32_t rowAdv = iVar1 + ((((iVar2 << 30) - iVar2) + iVar8) << 2);
        uint32_t src = srcBase;
        uint32_t dst = destBase;
        uint32_t octr = rowCount;
        uint32_t ictr = colCount;
        do {
            do {
                uint32_t sv = Load32_49a8a0(src - 4);
                src -= 4;
                uint32_t dv = Load32_49a8a0(dst);
                Store32_49a8a0(dst, BlendPixel_49a8a0(sv, dv, c2a, c2b, c1a));
                dst += 4;
                ictr--;
            } while (ictr != 0);
            dst += stride;
            src += rowAdv;
            ictr = colCount;
            octr--;
        } while (octr != 0);
    } else {
        uint32_t srcStep = (0u - FIELD(uint32_t, self, 0x98)) << 2;
        uint32_t uVar9 = FIELD(uint32_t, self, 0x8c);
        uint32_t rowFrac = FIELD(uint32_t, self, 0x9c);
        uint32_t uVar10 = FIELD(uint32_t, self, 0x90);
        uint32_t uVar3 = FIELD(uint32_t, self, 0xa0);
        uint32_t iVar4 = FIELD(uint32_t, self, 0x94);
        uint32_t iVar5 = FIELD(uint32_t, self, 0xa4);
        uint32_t srcRowAdv = FIELD(uint32_t, self, 0xa8) * iVar1;

        uint32_t dst = destBase;
        uint32_t srcRowBase = srcBase;
        uint32_t octr = rowCount;
        do {
            uint32_t src = srcRowBase;
            uint32_t colFrac = uVar9;
            uint32_t ictr = colCount;
            do {
                uint32_t sv = Load32_49a8a0(src - 4);
                src += srcStep;
                uint32_t dv = Load32_49a8a0(dst);
                Store32_49a8a0(dst, BlendPixel_49a8a0(sv, dv, c2a, c2b, c1a));
                dst += 4;
                uint32_t prev = colFrac;
                colFrac = prev + uVar10;
                if (colFrac < prev) {
                    src -= 4;
                    colFrac -= iVar4;
                }
                ictr--;
            } while (ictr != 0);
            dst += stride;
            srcRowBase += srcRowAdv;
            ictr = colCount;
            uint32_t prevR = rowFrac;
            rowFrac = prevR + uVar3;
            if (rowFrac < prevR) {
                srcRowBase += iVar1;
                rowFrac -= iVar5;
            }
            octr--;
        } while (octr != 0);
    }

    return 0;
}
