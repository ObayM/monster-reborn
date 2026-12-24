#include "../decomp.h"

/* Updates scroll state, clears previous entries, and blits the newly selected layers */
GAME_FN(0x47d160, THISCALL, uint32_t, Scroll_UpdateAndBlit_47d160, (uint8_t *self)) {
    uint8_t *esi;
    uint8_t *edi;
    uint8_t *edi2;
    uint8_t *obj;
    uint8_t *arr;
    uint8_t *entry;
    uint8_t *blitSelf;
    uint32_t *slotA;
    uint32_t *slotB;
    uint32_t v10;
    uint32_t p1e8;
    uint32_t idx;
    int32_t t;
    int32_t quot;
    int32_t rem;

    CALL_THIS(0x41b250, self);

    if (*(uint32_t *)(self + 0x14) == *(uint32_t *)(self + 0x10))
        return *(uint32_t *)(self + 0x14);

    esi = self + 0x1e0;
    slotA = (uint32_t *)((uint8_t *)guest_frame() + 0x4);
    slotB = (uint32_t *)((uint8_t *)guest_frame() + 0x8);

    obj = *(uint8_t **)(self + 0x230);
    *slotA = 0;
    CALL_THIS(*(uint32_t *)(*(uint32_t *)obj), obj, (uint32_t)slotA);

    idx = *slotA;
    CALL_THIS(*(uint32_t *)(*(uint32_t *)esi + 8), esi, idx, 0xffffffffu);

    arr = *(uint8_t **)(esi + 0x28);
    idx = *slotA;
    *(uint32_t *)(arr + idx * 4) = 0;

    arr = *(uint8_t **)(esi + 0x60);
    idx = *slotA;
    entry = *(uint8_t **)(arr + idx * 8 + 4);
    *(uint8_t *)(entry + 0x7a) = 1;

    edi = (uint8_t *)GAME_VAR(uint32_t, 0x5f2ff8);
    v10 = *(uint32_t *)(self + 0x10);
    p1e8 = *(uint32_t *)(self + 0x1e8);
    *slotA = v10;
    obj = *(uint8_t **)(edi + 0x50);
    t = (int32_t)*(uint32_t *)(p1e8 + 4);
    CALL_THIS(*(uint32_t *)(*(uint32_t *)obj), obj, (uint32_t)slotA);

    idx = *slotA;
    CALL_THIS(*(uint32_t *)(*(uint32_t *)edi + 8), edi, idx, 0xffffffffu);

    arr = *(uint8_t **)(edi + 0x28);
    idx = *slotA;
    *slotB = 0;
    *(uint32_t *)(arr + idx * 4) = 0;

    arr = *(uint8_t **)(edi + 0x60);
    idx = *slotA;
    edi2 = *(uint8_t **)(arr + idx * 8 + 4);

    obj = *(uint8_t **)(esi + 0x50);
    CALL_THIS(*(uint32_t *)(*(uint32_t *)obj), obj, (uint32_t)slotB);

    idx = *slotB;
    CALL_THIS(*(uint32_t *)(*(uint32_t *)esi + 8), esi, idx, 0xffffffffu);

    arr = *(uint8_t **)(esi + 0x28);
    idx = *slotB;
    *(uint32_t *)(arr + idx * 4) = 0;

    quot = t / 1000;
    rem = t % 1000;

    arr = *(uint8_t **)(esi + 0x60);
    idx = *slotB;
    blitSelf = *(uint8_t **)(arr + idx * 8 + 4);

    return CALL_THIS(0x4ad9c0, blitSelf, edi2, quot, rem, 0, 0, 0);
}
