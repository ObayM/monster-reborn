#include "../decomp.h"

/* runs two virtual queries, maps a slot index through two tables, then hit-tests a point against the mapped object */
GAME_FN(0x43ac70, THISCALL, uint32_t, DuelList_HitTest, (uint8_t *self)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t *slotX = (uint32_t *)(frame + 0x18);   /* local E-4, [esp+0x18] */
    uint32_t *slotY = (uint32_t *)(frame + 0x14);   /* local E-8, [esp+0x14] */
    uint32_t *slotI = (uint32_t *)(frame + 0x10);   /* local E-0xc, [esp+0x10] */
    uint32_t g, obj90, edi, idx, arr, tbl, o, r;
    int32_t bx, by;

    g = (uint32_t)Mouse_Object;
    CALL_THIS(*(uint32_t *)(*(uint32_t *)g + 4), g,
              (uint32_t)(uintptr_t)slotX, (uint32_t)(uintptr_t)slotY);

    bx = (int32_t)(*(uint32_t *)(self + 0x1c) - (uint32_t)(*(int32_t *)(self + 0x2c) / 2));
    by = (int32_t)(*(uint32_t *)(self + 0x20) - (uint32_t)(*(int32_t *)(self + 0x30) / 2));

    *slotI = (uint32_t)self[0x1fc];

    obj90 = *(uint32_t *)(self + 0x90);
    CALL_THIS(*(uint32_t *)(*(uint32_t *)obj90), obj90, (uint32_t)(uintptr_t)slotI);

    idx = *slotI;
    edi = (uint32_t)(uintptr_t)(self + 0x40);
    CALL_THIS(*(uint32_t *)(*(uint32_t *)edi + 8), edi, idx, 0xffffffffu);

    idx = *slotI;
    arr = *(uint32_t *)(edi + 0x28);
    *(uint32_t *)(arr + idx * 4u) = 0;

    tbl = *(uint32_t *)(edi + 0x60);
    idx = *slotI;
    o = *(uint32_t *)(tbl + idx * 8u + 4u);

    r = CALL_THIS(*(uint32_t *)(*(uint32_t *)o + 0x6c), o,
                  (uint32_t)(*slotX - (uint32_t)bx),
                  (uint32_t)(*slotY - (uint32_t)by));
    if (r != 0)
        return (r & 0xffffff00u) | 1u;

    if (*(uint32_t *)(self + 0x38) == 1) {
        uint32_t obj = (uint32_t)(uintptr_t)(self + 0x1c0);
        CALL_THIS(*(uint32_t *)(*(uint32_t *)obj + 0x30), obj);
        return (*(uint32_t *)(self + 0x1e4) == 3) ? 1u : 0u;
    }
    return 0;
}
