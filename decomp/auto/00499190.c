#include "../decomp.h"

static uint32_t ror8_499190(uint32_t x) { return (x >> 8) | (x << 24); }

static uint32_t load32_499190(uint32_t addr) { return *(uint32_t *)(uintptr_t)addr; }
static uint8_t load8_499190(uint32_t addr) { return *(uint8_t *)(uintptr_t)addr; }
static void store32_499190(uint32_t addr, uint32_t val) { *(uint32_t *)(uintptr_t)addr = val; }

static uint32_t blend_pixel_499190(uint32_t src, uint32_t dst, uint32_t cA, uint32_t cB, uint32_t cComb)
{
    uint64_t prod;
    uint32_t v1, v3, p, r;
    uint32_t eax, ebx, ecx, edx;

    ebx = ((src & 0x00ff0000u) >> 16) | ((dst & 0x00ff0000u) << 8);
    eax = ror8_499190(src) & 0xff0000ffu;
    prod = (uint64_t)eax * (uint64_t)cA;
    eax = (uint32_t)prod;
    edx = (uint32_t)(prod >> 32);
    edx >>= 24;
    eax &= 0x0000ff00u;
    v1 = eax | edx;

    eax = ebx;
    prod = (uint64_t)eax * (uint64_t)cComb;
    eax = (uint32_t)prod;
    edx = (uint32_t)(prod >> 32);
    eax &= 0x0000ff00u;
    eax <<= 8;
    edx &= 0xff000000u;
    p = eax | v1;
    edx >>= 8;
    ecx = edx;

    eax = ror8_499190(dst) & 0xff0000ffu;
    prod = (uint64_t)eax * (uint64_t)cB;
    eax = (uint32_t)prod;
    edx = (uint32_t)(prod >> 32);
    edx >>= 24;
    eax &= 0x0000ff00u;
    v3 = eax | edx;
    r = v3 | ecx;

    eax = r & p;
    eax <<= 1;
    ecx = (r ^ p) & 0x00fefefeu;
    eax += ecx;
    eax &= 0x01010100u;
    eax >>= 8;
    eax += 0x007f7f7fu;
    eax ^= 0x007f7f7fu;
    ebx = p + r;
    ebx -= eax;
    ebx |= eax;
    return ebx;
}

/* draws/blends a clipped rectangular region into the target surface */
GAME_FN(0x499190, THISCALL, uint32_t, Canvas_DrawMix, (uint8_t *self, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4, uint32_t arg5, uint32_t arg6, uint32_t arg7, uint32_t arg8)) {
    uint32_t self_addr = (uint32_t)(uintptr_t)self;
    uint32_t child = load32_499190(arg1 + 8);

    if (CALL(Canvas_ClipBlit, self, arg1, arg2, arg3, arg6, arg7, arg8) != 0)
        return 0;

    uint32_t width = load32_499190(self_addr + 0x80) - load32_499190(self_addr + 0x78);
    uint32_t height = load32_499190(self_addr + 0x84) - load32_499190(self_addr + 0x7c);
    uint32_t src_stride = load32_499190(child + 0x28);
    uint32_t dst_stride = load32_499190(self_addr + 0x28);
    uint32_t x68_4 = load32_499190(self_addr + 0x68) << 2;

    uint32_t src_step = (src_stride - (load32_499190(self_addr + 0x70) << 2)) + x68_4;
    uint32_t row_adjust = dst_stride - (width << 2);
    uint32_t src_addr = load32_499190(self_addr + 0x6c) * src_stride + load32_499190(child + 8) + x68_4;
    uint32_t dst_addr = dst_stride * load32_499190(self_addr + 0x7c) +
                        (load32_499190(self_addr + 0x78) << 2) +
                        load32_499190(self_addr + 8);

    uint32_t cA = ror8_499190(arg5) & 0xff0000ffu;
    uint32_t cB = ror8_499190(arg4) & 0xff0000ffu;
    uint32_t cComb = ((arg5 & 0x00ff0000u) >> 16) | ((arg4 & 0x00ff0000u) << 8);

    if (load8_499190(self_addr + 0x89) == 1) {
        uint32_t src_ptr = src_addr;
        uint32_t dst_ptr = dst_addr;
        uint32_t outer = height;

        do {
            uint32_t inner = width;
            do {
                uint32_t s = load32_499190(src_ptr);
                src_ptr += 4;
                uint32_t d = load32_499190(dst_ptr);
                store32_499190(dst_ptr, blend_pixel_499190(s, d, cA, cB, cComb));
                dst_ptr += 4;
            } while (--inner != 0);

            dst_ptr += row_adjust;
            src_ptr += src_step;
        } while (--outer != 0);
    } else {
        uint32_t a8 = load32_499190(self_addr + 0xa8);
        uint32_t a4 = load32_499190(self_addr + 0xa4);
        uint32_t a0 = load32_499190(self_addr + 0xa0);
        uint32_t a9c = load32_499190(self_addr + 0x9c);
        uint32_t a98 = load32_499190(self_addr + 0x98);
        uint32_t a94 = load32_499190(self_addr + 0x94);
        uint32_t a90 = load32_499190(self_addr + 0x90);
        uint32_t a8c = load32_499190(self_addr + 0x8c);

        uint32_t inner_step = a98 << 2;
        uint32_t outer_src_step = a8 * src_stride;
        uint32_t accumY = a9c;
        uint32_t saved_src = src_addr;
        uint32_t dst_ptr = dst_addr;
        uint32_t outer = height;

        do {
            uint32_t accumX = a8c;
            uint32_t src_ptr = saved_src;
            uint32_t inner = width;

            do {
                uint32_t s = load32_499190(src_ptr);
                src_ptr += inner_step;
                uint32_t d = load32_499190(dst_ptr);
                store32_499190(dst_ptr, blend_pixel_499190(s, d, cA, cB, cComb));
                dst_ptr += 4;

                uint32_t oldX = accumX;
                accumX += a90;
                if (accumX < oldX) {
                    src_ptr += 4;
                    accumX -= a94;
                }
            } while (--inner != 0);

            dst_ptr += row_adjust;
            saved_src += outer_src_step;

            uint32_t oldY = accumY;
            accumY += a0;
            if (accumY < oldY) {
                saved_src += src_stride;
                accumY -= a4;
            }
        } while (--outer != 0);
    }

    return 0;
}
