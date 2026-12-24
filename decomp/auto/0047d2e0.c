#include "../decomp.h"

/* Clears a selected slot and dispatches a six-argument virtual callback on the supplied object. */
GAME_FN(0x47d2e0, THISCALL, uint32_t, sub_47d2e0, (uint8_t *self, uint32_t arg1, uint32_t arg2))
{
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t *slot = (uint32_t *)(frame + 0x10);

    *slot = 3u;

    uint32_t objA = *(uint32_t *)(self + 0x230);
    uint32_t vtA = *(uint32_t *)objA;
    uint32_t tmp = *(uint32_t *)(self + 0x1e8);
    uint32_t ebx_val = *(uint32_t *)(tmp + 0x1c);

    CALL_THIS(*(uint32_t *)vtA, objA, (uint32_t)slot);

    uint32_t idx1 = *slot;
    uint8_t *objB = self + 0x1e0;
    uint32_t vtB = *(uint32_t *)objB;
    CALL_THIS(*(uint32_t *)(vtB + 8), objB, idx1, 0xffffffffu);

    uint32_t arr = *(uint32_t *)(self + 0x208);
    uint32_t idx2 = *slot;
    *(uint32_t *)(arr + idx2 * 4u) = 0u;

    uint32_t diff = *(uint32_t *)(self + 0x1c8);
    uint32_t sub = *(uint32_t *)(self + 0x1b8);
    uint32_t final_this = *(uint32_t *)(frame + 0x18);
    diff = diff - sub - 1u;

    uint32_t vtFinal = *(uint32_t *)final_this;
    uint32_t final_base = *(uint32_t *)(self + 0x240);
    uint32_t idx3 = *slot;
    uint32_t first = *(uint32_t *)(final_base + idx3 * 8u + 4u);

    (void)arg1;
    (void)arg2;

    return CALL_THIS(*(uint32_t *)(vtFinal + 0xc), final_this, first, ebx_val, diff, 0u, 0u, 0u);
}
