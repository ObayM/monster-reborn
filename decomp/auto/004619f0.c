#include "../decomp.h"

/* updates objects for an index and returns whether two computed intervals overlap (low byte is the boolean result) */
GAME_FN(0x4619f0, THISCALL, uint32_t, sub_4619f0_4619f0, (uint8_t *self)) {
    uint8_t *frame = (uint8_t *)guest_frame();

    uint8_t *obj60 = *(uint8_t **)(self + 0x60);
    uint32_t val_bc = *(uint32_t *)(self + 0xbc);
    *(uint32_t *)(frame + 0x08) = val_bc;
    uint32_t *vtbl60 = *(uint32_t **)obj60;
    CALL_THIS(vtbl60[0], obj60, frame + 0x08);

    uint32_t idx = *(uint32_t *)(frame + 0x08);
    uint8_t *obj10 = self + 0x10;
    uint32_t *vtbl10 = *(uint32_t **)obj10;
    CALL_THIS(vtbl10[2], obj10, idx, 0xffffffffu);

    uint32_t *arr = *(uint32_t **)(self + 0x38);
    idx = *(uint32_t *)(frame + 0x08);
    arr[idx] = 0;

    uint8_t *array_base = *(uint8_t **)(self + 0x70);
    idx = *(uint32_t *)(frame + 0x08);
    uint8_t *obj = *(uint8_t **)(array_base + idx * 8 + 4);
    uint32_t *vtbl = *(uint32_t **)obj;
    CALL_THIS(vtbl[14], obj, frame + 0x14, frame + 0x20);

    CALL_THIS(0x4618f0u, self, frame + 0x0c, frame + 0x18);

    uint8_t *obj9c = *(uint8_t **)(self + 0x9c);
    uint32_t *vtbl9c = *(uint32_t **)obj9c;
    CALL_THIS(vtbl9c[1], obj9c, frame + 0x10, frame + 0x1c);

    uint32_t s1 = *(uint32_t *)(frame + 0x0c);
    uint32_t e1 = *(uint32_t *)(frame + 0x10);
    if ((int32_t)s1 >= (int32_t)e1) {
        return s1 & 0xffffff00u;
    }

    uint32_t sum1 = s1 + *(uint32_t *)(frame + 0x14);
    if ((int32_t)sum1 <= (int32_t)e1) {
        return sum1 & 0xffffff00u;
    }

    uint32_t s2 = *(uint32_t *)(frame + 0x18);
    uint32_t e2 = *(uint32_t *)(frame + 0x1c);
    if ((int32_t)s2 >= (int32_t)e2) {
        return s2 & 0xffffff00u;
    }

    uint32_t sum2 = s2 + *(uint32_t *)(frame + 0x20);
    if ((int32_t)sum2 <= (int32_t)e2) {
        return sum2 & 0xffffff00u;
    }

    return (sum2 & 0xffffff00u) | 1u;
}
