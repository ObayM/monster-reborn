#include "../decomp.h"

/* clears an entry, updates two sub-objects, and accumulates half-offsets into two output values */
GAME_FN(0x461960, THISCALL, void, Panel_GetCenter, (uint8_t *self, uint32_t *arg1, uint32_t *arg2)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t *slot0 = (uint32_t *)(frame + 0x0c);
    uint32_t *slot1 = (uint32_t *)(frame + 0x10);
    uint32_t *slot2 = (uint32_t *)(frame + 0x14);
    uint8_t *sub = self + 0x10;

    uint32_t *objA = (uint32_t *)FIELD(uint32_t, self, 0x60);
    *slot0 = 0;
    CALL_THIS(((uint32_t *)*objA)[0], objA, slot0);

    uint32_t idx = *slot0;
    uint32_t *vtblB = (uint32_t *)*(uint32_t *)sub;
    CALL_THIS(vtblB[2], sub, idx, 0xffffffffu);

    uint32_t *arr = (uint32_t *)FIELD(uint32_t, sub, 0x28);
    uint32_t idx2 = *slot0;
    arr[idx2] = 0;

    uint32_t *base = (uint32_t *)FIELD(uint32_t, sub, 0x60);
    uint32_t idx3 = *slot0;
    uint32_t *objC = (uint32_t *)FIELD(uint32_t, (uint8_t *)base + idx3 * 8, 4);
    uint32_t *vtblC = (uint32_t *)*objC;
    CALL_THIS(vtblC[0x38 / 4], objC, slot1, slot2);

    uint32_t *p1 = arg1;
    uint32_t *p2 = arg2;
    CALL(Panel_GetPosition, self, p1, p2);

    uint32_t l1 = *slot1;
    uint32_t a1 = p1[0];
    uint32_t h1 = (uint32_t)((int32_t)l1 / 2);
    uint32_t t1 = a1 + h1;
    uint32_t l2 = *slot2;
    p1[0] = t1;
    uint32_t a2 = p2[0];
    uint32_t h2 = (uint32_t)((int32_t)l2 / 2);
    p2[0] = a2 + h2;
}
