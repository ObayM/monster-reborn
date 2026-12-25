#include "../decomp.h"

/* advances an indexed position via a sine table, then drives two virtual objects and spawns the next effect */
GAME_FN(0x4877f0, THISCALL, uint32_t, FusionMark_Draw, (void *self_, uint32_t arg)) {
    uint8_t *self = (uint8_t *)self_;
    uint32_t p = *(uint32_t *)(self + 0x20);
    uint32_t A = *(uint32_t *)(self + 0x14);
    int32_t C = (int32_t)(A - 0x80u);

    if (*(uint8_t *)(uintptr_t)(p + 4u) == 0) {
        return A;
    }

    int32_t local1 = *(int32_t *)(uintptr_t)(p + 0x30u);
    int32_t local2 = *(int32_t *)(uintptr_t)(p + 0x34u);
    uint8_t *frame = (uint8_t *)guest_frame();
    *(int32_t *)(frame + 0xc) = local1;
    *(int32_t *)(frame + 0x10) = local2;

    int32_t *tbl = &GAME_VAR(int32_t, ADDR(Math_Cosines));
    uint32_t acc = *(uint32_t *)(self + 0x18);
    int32_t iVar2;
    int32_t iVar3;

    if (C < 0) {
        uint32_t idx = (uint32_t)C & 0x1ffu;
        int32_t v = tbl[idx];
        int32_t sh = (int32_t)((uint32_t)v << 2);
        acc = acc + (uint32_t)(sh >> 16);
        iVar2 = (int32_t)((uint32_t)A << 9);
        iVar3 = (int32_t)((uint32_t)v * 160u) >> 16;
    } else if (C == 0) {
        acc = acc + 4u;
        iVar2 = 0x10000;
        iVar3 = 0xa0;
    } else {
        int32_t half = C / 2;
        uint32_t idx1 = ((uint32_t)half - 0x80u) & 0x1ffu;
        int32_t v1 = tbl[idx1];
        int32_t sh = (int32_t)((uint32_t)v1 << 2);
        acc = acc + (uint32_t)((sh >> 16) + 4);
        if (C < 0x80) {
            iVar2 = 0x10000;
        } else {
            iVar2 = (int32_t)((uint32_t)C << 9);
        }
        uint32_t idx2 = (uint32_t)half & 0x1ffu;
        int32_t v2 = tbl[idx2];
        iVar3 = (int32_t)((uint32_t)v2 * 176u) >> 16;
    }
    *(uint32_t *)(self + 0x18) = acc;

    uint32_t *slot = (uint32_t *)(frame + 8);
    *slot = 0;

    uint32_t obj74 = *(uint32_t *)(self + 0x74);
    uint32_t vtbl74 = *(uint32_t *)(uintptr_t)obj74;
    CALL_THIS(*(uint32_t *)(uintptr_t)vtbl74, obj74, (uint32_t)(uintptr_t)slot);
    uint32_t idx = *slot;

    uint32_t vtbl24 = *(uint32_t *)(self + 0x24);
    uint32_t fn24 = *(uint32_t *)(uintptr_t)(vtbl24 + 8u);
    CALL_THIS(fn24, (uint32_t)(uintptr_t)(self + 0x24), idx, 0xffffffffu);

    uint32_t arr4c = *(uint32_t *)(self + 0x4c);
    *(uint32_t *)(uintptr_t)(arr4c + idx * 4u) = 0;

    uint32_t arr84 = *(uint32_t *)(self + 0x84);
    uint32_t a2 = *(uint32_t *)(uintptr_t)(arr84 + idx * 8u + 4u);
    uint32_t angle = 0u - acc;

    uint32_t ret = CALL(Sprite_DrawBlendedRotated, arg, a2, (uint32_t)local1, (uint32_t)local2,
                              angle, (uint32_t)iVar2, (uint32_t)iVar2, (uint32_t)iVar3);
    return ret;
}
