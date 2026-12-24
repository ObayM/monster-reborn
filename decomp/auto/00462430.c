#include "../decomp.h"

/* builds a string, updates two timers, and passes a shared ref to a virtual method */
GAME_FN(0x462430, THISCALL, void, sub_462430_462430, (uint32_t self, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t temp_ptr = (uint32_t)(frame - 0x10);
    volatile uint32_t v[4];
    uint32_t ref[4];
    uint32_t ebp, eax;

    uint32_t arg1_val = *(volatile uint32_t *)(frame + 0x48);
    ebp = CALL_THIS(0x40e960, (uint32_t)(frame + 0x28), arg1_val, (uint32_t)(frame + 0x48));
    eax = CALL_THIS(0x40e960, (uint32_t)(frame + 0x18), 0x5eb5e0, (uint32_t)(frame + 0x13));

    *(volatile uint32_t *)(frame + 0x14) = temp_ptr;

    CALL_CDECL(0x40eed0, (uint32_t)v, eax, ebp);

    {
        uint32_t edi = self + 0x10;
        uint32_t vtbl = *(volatile uint32_t *)(edi);
        uint32_t fn = *(volatile uint32_t *)(vtbl);
        CALL_THIS(fn, edi, v[0], v[1], v[2], v[3]);
    }

    CALL_THIS(0x402850, (uint32_t)(frame + 0x18), 1);
    CALL_THIS(0x402850, (uint32_t)(frame + 0x28), 1);

    *(volatile uint32_t *)(frame + 0x48) = temp_ptr;

    {
        uint32_t p = *(volatile uint32_t *)(self + 0x18);
        int32_t tv = *(volatile int32_t *)(p + 4);
        *(volatile int32_t *)(self + 0xac) = tv / 1000;
        uint32_t p2 = *(volatile uint32_t *)(self + 0x18);
        int32_t tv2 = *(volatile int32_t *)(p2 + 4);
        *(volatile int32_t *)(self + 0xb4) = tv2 % 1000;
    }

    ref[0] = 0x5db008;
    if (*(volatile uint32_t *)(frame + 0x54) != 0) {
        ref[2] = (uint32_t)(frame + 0x4c);
        uint32_t prev = *(volatile uint32_t *)(frame + 0x58);
        ref[3] = prev;
        *(volatile uint32_t *)(prev + 8) = temp_ptr;
        *(volatile uint32_t *)(frame + 0x58) = temp_ptr;
    } else {
        ref[2] = 0;
        ref[3] = 0;
    }
    ref[1] = *(volatile uint32_t *)(frame + 0x50);

    {
        uint32_t self_vtbl = *(volatile uint32_t *)(self);
        uint32_t fn = *(volatile uint32_t *)(self_vtbl + 0x20);
        CALL_THIS(fn, self, ref[0], ref[1], ref[2], ref[3]);
    }

    *(volatile uint32_t *)(frame + 0x4c) = 0x5db008;
    {
        uint32_t next = *(volatile uint32_t *)(frame + 0x54);
        if (next != 0) {
            if (next == (uint32_t)(frame + 0x4c)) {
                uint32_t obj = *(volatile uint32_t *)(frame + 0x50);
                if (obj != 0) {
                    uint32_t obj_vtbl = *(volatile uint32_t *)(obj);
                    uint32_t fn = *(volatile uint32_t *)(obj_vtbl + 0x24);
                    CALL_THIS(fn, obj, 1);
                }
            } else {
                uint32_t prev = *(volatile uint32_t *)(frame + 0x58);
                *(volatile uint32_t *)(next + 0xc) = prev;
                uint32_t prev2 = *(volatile uint32_t *)(frame + 0x58);
                uint32_t next2 = *(volatile uint32_t *)(frame + 0x54);
                *(volatile uint32_t *)(prev2 + 8) = next2;
            }
        }
    }
}
