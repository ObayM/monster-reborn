#include "../decomp.h"

/* fills a 256-entry color ramp; the output buffer may overlap its own stack arguments, which are re-read as the original does */
static uint32_t BuildColorRamp_ReadU32(const volatile uint8_t *p)
{
    return (uint32_t)p[0]
         | ((uint32_t)p[1] << 8)
         | ((uint32_t)p[2] << 16)
         | ((uint32_t)p[3] << 24);
}

static void BuildColorRamp_WriteU32(volatile uint8_t *p, uint32_t v)
{
    p[0] = (uint8_t)v;
    p[1] = (uint8_t)(v >> 8);
    p[2] = (uint8_t)(v >> 16);
    p[3] = (uint8_t)(v >> 24);
}

static void BuildColorRamp_WriteU8(uint32_t addr, uint8_t v)
{
    *(volatile uint8_t *)(uintptr_t)addr = v;
}

GAME_FN(0x4cd6b0, THISCALL, uint32_t, BuildColorRamp_4cd6b0,
        (void *self, int32_t start_arg, int32_t end_arg,
         uint32_t color0_arg, uint32_t color1_arg))
{
    volatile uint8_t *frame = (volatile uint8_t *)guest_frame();

    uint32_t start_bits = BuildColorRamp_ReadU32(frame + 0x18);
    int32_t start = (int32_t)start_bits;
    uint32_t ebx = BuildColorRamp_ReadU32(frame + 0x20);

    uint32_t base = (uint32_t)(uintptr_t)self;
    uint32_t edx = base;

    BuildColorRamp_WriteU32(frame + 0x10, base);

    if (start >= 0) {
        uint32_t i = 0;
        for (;;) {
            if ((int32_t)i >= 0x100)
                break;
            BuildColorRamp_WriteU8(base + i, (uint8_t)ebx);
            i++;
            if (!((int32_t)i <= start))
                break;
        }
    }

    uint32_t end_bits = BuildColorRamp_ReadU32(frame + 0x1c);
    int32_t end_i = (int32_t)end_bits;

    uint32_t idx = start_bits + 1u;
    if ((int32_t)idx < end_i) {
        uint32_t k = idx - start_bits;
        for (;;) {
            if ((int32_t)idx >= 0x100)
                break;

            uint32_t a = BuildColorRamp_ReadU32(frame + 0x24);
            a = a - ebx;
            uint32_t prod = a * k;

            int32_t num = (int32_t)prod;
            int32_t den = (int32_t)(end_bits - start_bits);
            int32_t q = num / den;

            ebx = BuildColorRamp_ReadU32(frame + 0x20);
            uint32_t val = (uint32_t)q + ebx;
            int32_t sv = (int32_t)val;

            if (sv < 0)
                val = 0;
            else if (sv > 0xff)
                val = 0xff;

            edx = BuildColorRamp_ReadU32(frame + 0x10);
            idx++;
            k++;
            BuildColorRamp_WriteU8(edx + idx - 1u, (uint8_t)val);

            if (!((int32_t)idx < end_i))
                break;
        }
    }

    int32_t fill_start;
    if (end_i < 0)
        fill_start = 0;
    else if (end_i >= 0x100)
        return edx;
    else
        fill_start = end_i;

    uint8_t fill = frame[0x24];
    uint32_t count = 0x100u - (uint32_t)fill_start;
    uint32_t dest = edx + (uint32_t)fill_start;

    for (uint32_t n = 0; n < count; n++)
        BuildColorRamp_WriteU8(dest + n, fill);

    return edx;
}
