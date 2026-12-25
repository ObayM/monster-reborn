#include "../decomp.h"

static uint32_t read32(uint32_t addr) { return *(uint32_t *)addr; }
static void write32(uint32_t addr, uint32_t val) { *(uint32_t *)addr = val; }
static unsigned char read8(uint32_t addr) { return *(unsigned char *)addr; }

/* blits a rectangular tile region, preserving the destination high byte; returns 0 */
GAME_FN(0x4a3e60, THISCALL, uint32_t, Canvas_FlipKeepAlpha, (void *self, void *arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4, uint32_t arg5, uint32_t arg6)) {
    uint32_t self_addr = (uint32_t)self;
    uint32_t arg1_addr = (uint32_t)arg1;
    uint32_t tile = read32(arg1_addr + 8);

    if (CALL(Canvas_ClipFlipBlit, self, arg1, arg2, arg3, arg4, arg5, arg6) != 0) {
        return 0;
    }

    uint32_t y1 = read32(self_addr + 0x84);
    uint32_t x0 = read32(self_addr + 0x78);
    uint32_t x1 = read32(self_addr + 0x80);
    uint32_t y0 = read32(self_addr + 0x7c);
    uint32_t height = y1 - y0;
    uint32_t width = x1 - x0;
    uint32_t stride = read32(self_addr + 0x28);
    uint32_t strideAdj = stride - (width << 2);
    uint32_t field70 = read32(self_addr + 0x70);
    uint32_t field6c = read32(self_addr + 0x6c);
    uint32_t tileStride = read32(tile + 0x28);
    uint32_t tileBase = read32(tile + 8);
    uint32_t destBase = stride * y0 + x0 * 4u + read32(self_addr + 8);
    uint32_t srcBase = field6c * tileStride + field70 * 4u + tileBase;
    unsigned char mode = read8(self_addr + 0x89);

    if (mode == 1) {
        uint32_t field68 = read32(self_addr + 0x68);
        uint32_t tmp = (field68 << 30) - field68 + field70;
        uint32_t delta = tileStride + tmp * 4u;
        uint32_t src = srcBase;
        uint32_t dst = destBase;
        uint32_t rows = height;

        do {
            uint32_t cols = width;
            do {
                uint32_t v = read32(src - 4);
                src -= 4;
                uint32_t d = read32(dst);
                write32(dst, (v & 0x00ffffffu) | (d & 0xff000000u));
                dst += 4;
                cols--;
            } while (cols != 0);

            dst += strideAdj;
            src += delta;
            rows--;
        } while (rows != 0);
    } else {
        uint32_t f98 = read32(self_addr + 0x98);
        uint32_t fA8 = read32(self_addr + 0xa8);
        uint32_t f8c = read32(self_addr + 0x8c);
        uint32_t f9c = read32(self_addr + 0x9c);
        uint32_t f90 = read32(self_addr + 0x90);
        uint32_t fA0 = read32(self_addr + 0xa0);
        uint32_t f94 = read32(self_addr + 0x94);
        uint32_t fA4 = read32(self_addr + 0xa4);
        uint32_t innerDelta = (0u - f98) << 2;
        uint32_t rowDelta = fA8 * tileStride;
        uint32_t outerAcc = f9c;
        uint32_t src = srcBase;
        uint32_t dst = destBase;
        uint32_t rows = height;

        do {
            uint32_t rowStartSrc = src;
            uint32_t innerAcc = f8c;
            uint32_t cols = width;

            do {
                uint32_t v = read32(src - 4);
                src += innerDelta;
                uint32_t d = read32(dst);
                write32(dst, (v & 0x00ffffffu) | (d & 0xff000000u));
                dst += 4;

                uint32_t sum = innerAcc + f90;
                uint32_t carry = sum < innerAcc;
                innerAcc = sum;
                if (carry) {
                    src -= 4;
                    innerAcc -= f94;
                }
                cols--;
            } while (cols != 0);

            src = rowStartSrc + rowDelta;
            dst += strideAdj;

            uint32_t outerSum = outerAcc + fA0;
            uint32_t outerCarry = outerSum < outerAcc;
            outerAcc = outerSum;
            if (outerCarry) {
                src += tileStride;
                outerAcc -= fA4;
            }
            rows--;
        } while (rows != 0);
    }

    return 0;
}
