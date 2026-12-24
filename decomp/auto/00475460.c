#include "../decomp.h"

/* stores configuration fields, runs three virtual helpers, and derives two state values */
GAME_FN(0x475460, THISCALL, uint32_t, sub_475460,
        (void *self, uint32_t a1, uint32_t a2, uint32_t a3,
         uint32_t a4, uint32_t a5, uint32_t a6)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t edi = *(uint32_t *)((char *)self + 0x20);

    *(uint32_t *)((char *)self + 0x3c) = a3;
    *(uint32_t *)((char *)self + 0x38) = a3;
    *(uint32_t *)((char *)self + 0x24) = a5;
    *(uint32_t *)((char *)self + 0x34) = a2;
    *(uint32_t *)((char *)self + 0x2c) = a1;
    *(uint32_t *)((char *)self + 0x30) = a6;
    *(uint32_t *)((char *)self + 0x40) = a4;

    *(uint32_t *)(frame + 0x18) = a1;

    uint32_t objA = *(uint32_t *)(edi + 0x50);
    uint32_t vtblA = *(uint32_t *)objA;
    CALL_THIS(*(uint32_t *)vtblA, objA, (uint32_t *)(frame + 0x18));

    uint32_t vtblEdi = *(uint32_t *)edi;
    CALL_THIS(*(uint32_t *)(vtblEdi + 8), edi,
              *(uint32_t *)(frame + 0x18), 0xffffffffu);

    uint32_t base = *(uint32_t *)(edi + 0x28);
    uint32_t idx0 = *(uint32_t *)(frame + 0x18);
    *(uint32_t *)(base + idx0 * 4) = 0;

    uint32_t arr = *(uint32_t *)(edi + 0x60);
    uint32_t idx1 = *(uint32_t *)(frame + 0x18);
    uint32_t this3 = *(uint32_t *)(arr + idx1 * 8 + 4);
    uint32_t vtbl3 = *(uint32_t *)this3;
    CALL_THIS(*(uint32_t *)(vtbl3 + 0x38), this3,
              (uint32_t *)(frame + 0x20), (uint32_t *)(frame + 0x14));

    uint32_t v5 = *(uint32_t *)(frame + 0x20);
    uint32_t v2 = *(uint32_t *)(frame + 0x14);

    *(uint32_t *)((char *)self + 0xcc) = v5;
    int32_t quotient = (int32_t)v2 / (int32_t)a2;
    *(uint32_t *)((char *)self + 0xd0) = (uint32_t)quotient;
    return (uint32_t)quotient;
}
