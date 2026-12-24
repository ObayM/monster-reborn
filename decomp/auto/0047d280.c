#include "../decomp.h"

/* Clears the indexed table entry and invokes the argument object's slot callback */
GAME_FN(0x47d280, THISCALL, void, sub_47d280, (uint8_t *self, uint8_t *arg))
{
    uint8_t *base;
    uint32_t *local;
    uint8_t *obj;
    uint32_t *vt;
    uint8_t *arr;
    uint8_t *slots;
    uint8_t *a;
    uint32_t idx;
    uint32_t elem;

    base = self + 0x1e0;
    local = (uint32_t *)((uint8_t *)guest_frame() + 4);
    *local = 0;

    obj = *(uint8_t **)(base + 0x50);
    vt = *(uint32_t **)obj;
    CALL_THIS(vt[0], obj, local);

    vt = *(uint32_t **)base;
    CALL_THIS(vt[2], base, *local, 0xffffffffu);

    arr = *(uint8_t **)(base + 0x28);
    idx = *local;
    a = *(uint8_t **)((uint8_t *)guest_frame() + 0xc);
    *(uint32_t *)(arr + idx * 4) = 0;

    slots = *(uint8_t **)(base + 0x60);
    idx = *local;
    vt = *(uint32_t **)a;
    elem = *(uint32_t *)(slots + idx * 8 + 4);

    CALL_THIS(vt[3], a, elem, 0, 0, 0, 0, 0);
}
