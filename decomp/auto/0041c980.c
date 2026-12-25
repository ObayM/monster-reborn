#include "../decomp.h"

/* issues up to three rectangle/layout draws through param2's virtual method */
GAME_FN(0x41c980, THISCALL, uint32_t, DetailScrollBar_Draw, (uint8_t *self, uint8_t *param2))
{
    volatile uint32_t *rect = (volatile uint32_t *)((uint8_t *)guest_frame() + 0x0c);

    if (FIELD(uint8_t, self, 0x3c) == 0) {
        uint32_t p64 = FIELD(uint32_t, self, 0x64);
        uint32_t src = p64 + 0x18;
        uint32_t a1, a2, fn;

        rect[0] = *(uint32_t *)(uintptr_t)src;
        rect[1] = *(uint32_t *)(uintptr_t)(src + 0x04);
        rect[2] = *(uint32_t *)(uintptr_t)(src + 0x08);
        rect[2] = FIELD(uint32_t, self, 0x44);
        rect[3] = *(uint32_t *)(uintptr_t)(src + 0x0c);

        a1 = FIELD(uint32_t, self, 0x18) + FIELD(uint32_t, self, 0x14);
        a2 = FIELD(uint32_t, self, 0x20) + FIELD(uint32_t, self, 0x1c);
        fn = *(uint32_t *)(uintptr_t)(FIELD(uint32_t, param2, 0) + 0x0c);
        CALL_THIS(fn, param2, p64, a1, a2, (uint32_t)(uintptr_t)rect, 0, 0);
        return 0;
    }

    {
        uint32_t c28 = FIELD(uint32_t, self, 0x28);
        uint32_t a0, a1, a2, fn;

        if (c28 == 0xffffffffu) {
            rect[0] = 0x20;
            rect[1] = 0;
            rect[2] = 0x30;
            rect[3] = 0x10;
        } else {
            rect[0] = 0x10;
            rect[1] = 0;
            rect[2] = 0x20;
            rect[3] = 0x10;
        }

        a0 = FIELD(uint32_t, self, 0x64);
        a1 = FIELD(uint32_t, self, 0x18) + FIELD(uint32_t, self, 0x14);
        a2 = FIELD(uint32_t, self, 0x20) + FIELD(uint32_t, self, 0x1c);
        fn = *(uint32_t *)(uintptr_t)(FIELD(uint32_t, param2, 0) + 0x0c);
        CALL_THIS(fn, param2, a0, a1, a2, (uint32_t)(uintptr_t)rect, 0, 0);
    }

    {
        uint32_t c28 = FIELD(uint32_t, self, 0x28);
        uint32_t val4c = FIELD(uint32_t, self, 0x4c);
        uint32_t a0, a1, a2, fn;

        if (c28 == 1) {
            rect[0] = 0x20;
            rect[2] = 0x30;
            rect[1] = val4c + 0x10;
            rect[3] = val4c + 0x20;
        } else {
            rect[0] = 0x10;
            rect[2] = 0x20;
            rect[1] = val4c + 0x10;
            rect[3] = val4c + 0x20;
        }

        a0 = FIELD(uint32_t, self, 0x64);
        a1 = FIELD(uint32_t, self, 0x18) + FIELD(uint32_t, self, 0x14);
        a2 = FIELD(uint32_t, self, 0x44) + val4c
           + FIELD(uint32_t, self, 0x1c) + FIELD(uint32_t, self, 0x20);
        fn = *(uint32_t *)(uintptr_t)(FIELD(uint32_t, param2, 0) + 0x0c);
        CALL_THIS(fn, param2, a0, a1, a2, (uint32_t)(uintptr_t)rect, 0, 0);
    }

    {
        uint32_t mode = FIELD(uint32_t, self, 0x2c);
        uint32_t offset;
        uint32_t a0, a1, a2, fn;

        rect[0] = 0x10;
        rect[1] = 0x10;
        rect[2] = 0x20;
        rect[3] = 0x20;

        if (mode == 3) {
            offset = FIELD(uint32_t, self, 0x30);
        } else {
            uint32_t a = FIELD(uint32_t, self, 0x4c);
            uint32_t b = FIELD(uint32_t, self, 0x48);
            uint32_t c = FIELD(uint32_t, self, 0x58);
            uint32_t d = FIELD(uint32_t, self, 0x5c);
            uint32_t e = FIELD(uint32_t, self, 0x54);
            uint32_t prod = (a - b) * (e - c);
            int32_t den = (int32_t)(d - c);
            int32_t half = den / 2;
            uint32_t num_bits = prod + (uint32_t)half;
            offset = (uint32_t)((int32_t)num_bits / den);
        }

        a0 = FIELD(uint32_t, self, 0x64);
        a1 = FIELD(uint32_t, self, 0x18) + FIELD(uint32_t, self, 0x14);
        a2 = FIELD(uint32_t, self, 0x44) + FIELD(uint32_t, self, 0x1c)
           + offset + FIELD(uint32_t, self, 0x20);
        fn = *(uint32_t *)(uintptr_t)(FIELD(uint32_t, param2, 0) + 0x0c);
        CALL_THIS(fn, param2, a0, a1, a2, (uint32_t)(uintptr_t)rect, 0, 0);
    }

    return 0;
}
