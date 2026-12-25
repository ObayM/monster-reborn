#include "../decomp.h"

static uint32_t Read32_498700(uint32_t addr) {
    return *(uint32_t *)(uintptr_t)addr;
}

static void Write32_498700(uint32_t addr, uint32_t value) {
    *(uint32_t *)(uintptr_t)addr = value;
}

/* Copies a rectangular region from one surface to another, skipping a key color. */
GAME_FN(0x498700, THISCALL, uint32_t, Canvas_DrawKeyed,
        (uint8_t *self, uint32_t a1, uint32_t a2, uint32_t a3,
         uint32_t a4, uint32_t a5, uint32_t a6)) {
    uint32_t v1 = FIELD(uint32_t, (uint8_t *)(uintptr_t)a1, 8);
    uint32_t ret;

    ret = CALL(Canvas_ClipBlit, self, a1, a2, a3, a4, a5, a6);
    if (ret != 0) {
        return 0;
    }

    {
        uint32_t width = FIELD(uint32_t, self, 0x80) - FIELD(uint32_t, self, 0x78);
        uint32_t height = FIELD(uint32_t, self, 0x84) - FIELD(uint32_t, self, 0x7c);
        uint32_t stride = FIELD(uint32_t, (uint8_t *)(uintptr_t)v1, 0x28);
        uint32_t self68x4 = FIELD(uint32_t, self, 0x68) << 2;
        uint32_t self70x4 = FIELD(uint32_t, self, 0x70) << 2;
        uint32_t self28 = FIELD(uint32_t, self, 0x28);
        uint32_t srcRowAdj = (self68x4 - self70x4) + stride;
        uint32_t destRowAdj = self28 - (width << 2);
        uint32_t srcAddr =
            FIELD(uint32_t, self, 0x6c) * stride +
            FIELD(uint32_t, (uint8_t *)(uintptr_t)v1, 8) +
            self68x4;
        uint32_t destAddr =
            self28 * FIELD(uint32_t, self, 0x7c) +
            (FIELD(uint32_t, self, 0x78) << 2) +
            FIELD(uint32_t, self, 8);

        if (FIELD(uint8_t, self, 0x89) == 1) {
            uint32_t key = FIELD(uint32_t, (uint8_t *)(uintptr_t)v1, 0x50);
            uint32_t outer = height;

            do {
                uint32_t inner = width;
                do {
                    uint32_t value = Read32_498700(srcAddr);
                    srcAddr += 4;
                    if (value != key) {
                        Write32_498700(destAddr, value);
                    }
                    destAddr += 4;
                    inner--;
                } while (inner != 0);

                destAddr += destRowAdj;
                srcAddr += srcRowAdj;
                outer--;
            } while (outer != 0);
        } else {
            uint32_t rowSrcOffset =
                FIELD(uint32_t, self, 0xa8) * stride;
            uint32_t pixelInc =
                FIELD(uint32_t, self, 0x98) << 2;
            uint32_t uVar4 = FIELD(uint32_t, self, 0x8c);
            uint32_t uVar5 = FIELD(uint32_t, self, 0x90);
            uint32_t iVar3 = FIELD(uint32_t, self, 0x94);
            uint32_t uVar14 = FIELD(uint32_t, self, 0x9c);
            uint32_t uVar6 = FIELD(uint32_t, self, 0xa0);
            uint32_t iVar11 = FIELD(uint32_t, self, 0xa4);
            uint32_t key = FIELD(uint32_t, (uint8_t *)(uintptr_t)v1, 0x50);
            uint32_t outer = height;
            uint32_t edx = uVar14;

            do {
                uint32_t rowSrc = srcAddr;
                uint32_t ecx = uVar4;
                uint32_t inner = width;

                do {
                    uint32_t value = Read32_498700(srcAddr);
                    srcAddr += pixelInc;
                    if (value != key) {
                        Write32_498700(destAddr, value);
                    }
                    destAddr += 4;

                    {
                        uint32_t old = ecx;
                        uint32_t sum = old + uVar5;
                        ecx = sum;
                        if (sum < old) {
                            srcAddr += 4;
                            ecx -= iVar3;
                        }
                    }

                    inner--;
                } while (inner != 0);

                srcAddr = rowSrc;
                destAddr += destRowAdj;
                srcAddr += rowSrcOffset;

                {
                    uint32_t old = edx;
                    uint32_t sum = old + uVar6;
                    edx = sum;
                    if (sum < old) {
                        srcAddr += stride;
                        edx -= iVar11;
                    }
                }

                outer--;
            } while (outer != 0);
        }
    }

    return 0;
}
