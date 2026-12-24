#include "../decomp.h"

static uint32_t read_u32_4983f0(uint32_t addr)
{
    return *(const volatile uint32_t *)addr;
}

/* fills a clipped rectangle in step-sized blocks, replicating each block's first pixel */
GAME_FN(0x4983f0, THISCALL, uint32_t, FillRectBlocks_4983f0, (uint32_t self, uint32_t step, uint32_t inRect))
{
    uint8_t *frame = (uint8_t *)guest_frame();
    volatile uint32_t *S = (volatile uint32_t *)frame;

    if (step == 0)
        return 0xfffffffeu;

    uint32_t outAddr = (uint32_t)(uintptr_t)(frame + 0x40);
    uint32_t rect = CALL_THIS(0x496c10, self, outAddr, inRect);

    uint32_t x1 = read_u32_4983f0(rect);
    S[0x30 / 4] = x1;

    uint32_t y1 = read_u32_4983f0(rect + 4);
    uint32_t x2 = read_u32_4983f0(rect + 8);
    S[0x38 / 4] = x2;

    uint32_t y2 = read_u32_4983f0(rect + 12);
    S[0x3c / 4] = y2;

    uint32_t obj = CALL_THIS(0x496c00, self);
    S[0x10 / 4] = read_u32_4983f0(obj + 8);

    uint32_t eax = CALL_THIS(0x497810, self);

    uint32_t ecx = y1;
    uint32_t esi = y1;
    uint32_t ebp = y2;
    uint32_t ebx = step;

    if ((int32_t)y1 >= (int32_t)y2)
        return 0;

    uint32_t edx = 0u - ebx;
    S[0x2c / 4] = edx;

    edx = ebp - esi;
    S[0x58 / 4] = edx;

    edx = S[0x10 / 4];
    uint32_t edi = edx;
    esi = esi * edx;
    edi = edi * ebx;

    edx = S[0x30 / 4];
    edi = edi << 2;
    esi = esi + edx;

    S[0x24 / 4] = edi;
    eax = eax + (esi << 2);
    S[0x08 / 4] = eax;

    do {
        esi = ecx + ebx;
        S[0x28 / 4] = esi;

        if ((int32_t)esi <= (int32_t)ebp)
            S[0x0c / 4] = ebx;
        else
            S[0x0c / 4] = S[0x58 / 4];

        ecx = S[0x38 / 4];
        eax = edx;

        if ((int32_t)edx < (int32_t)ecx) {
            esi = S[0x08 / 4];
            edi = ebx;
            ebp = ecx;
            ecx = S[0x30 / 4];
            edi = 0u - edi;
            S[0x1c / 4] = edi;
            ebp = ebp - ecx;

            do {
                ecx = S[0x38 / 4];
                eax = eax + ebx;
                S[0x20 / 4] = eax;

                if ((int32_t)eax > (int32_t)ecx)
                    ebx = ebp;

                S[0x18 / 4] = read_u32_4983f0(esi);

                uint32_t rowPtr = esi;
                uint32_t blockH = S[0x0c / 4];

                if ((int32_t)blockH > 0) {
                    S[0x14 / 4] = blockH;

                    uint32_t rc;
                    do {
                        if ((int32_t)ebx > 0) {
                            uint32_t value = S[0x18 / 4];
                            uint32_t count = ebx;
                            uint32_t p = rowPtr;

                            for (uint32_t i = 0; i < count; ++i) {
                                *(volatile uint32_t *)(uintptr_t)p = value;
                                p += 4u;
                            }
                        }

                        rowPtr = rowPtr + (S[0x10 / 4] << 2);

                        rc = S[0x14 / 4] - 1u;
                        S[0x14 / 4] = rc;
                    } while (rc != 0);

                    edi = S[0x1c / 4];
                    eax = S[0x20 / 4];
                }

                ecx = S[0x54 / 4];
                ebx = S[0x54 / 4];
                ecx = ecx << 2;
                esi = esi + ecx;

                ecx = S[0x38 / 4];
                ebp = ebp + edi;
            } while ((int32_t)eax < (int32_t)ecx);

            ebp = S[0x3c / 4];
            edx = S[0x30 / 4];
            edi = S[0x24 / 4];
            esi = S[0x28 / 4];
        }

        eax = S[0x2c / 4];
        ecx = esi;

        esi = S[0x58 / 4];
        esi = esi + eax;
        S[0x58 / 4] = esi;

        esi = S[0x08 / 4];
        esi = esi + edi;
        S[0x08 / 4] = esi;
    } while ((int32_t)ecx < (int32_t)ebp);

    return 0;
}
