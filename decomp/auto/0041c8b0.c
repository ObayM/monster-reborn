#include "../decomp.h"

/* releases an entry: a manager hands out a slot index, the index is cleared/freed, then an event is dispatched */
GAME_FN(0x41c8b0, THISCALL, void, Event_ReleaseEntry_41c8b0, (uint8_t *self, uint32_t p1, uint32_t p2)) {
    uint32_t idx = 1;

    uint32_t *obj230 = *(uint32_t **)(self + 0x230);
    CALL_THIS(((uint32_t *)*obj230)[0], obj230, &idx);

    uint32_t *obj1e0 = (uint32_t *)(self + 0x1e0);
    CALL_THIS(((uint32_t *)*obj1e0)[2], obj1e0, idx, 0xffffffffu);

    uint32_t *table208 = *(uint32_t **)(self + 0x208);
    table208[idx] = 0;

    uint32_t *table240 = *(uint32_t **)(self + 0x240);
    uint32_t count = *(uint32_t *)(self + 0x1bc);
    uint32_t entry = *(uint32_t *)((uint8_t *)table240 + idx * 8 + 4);

    uint32_t *p1obj = (uint32_t *)p1;
    CALL_THIS(((uint32_t *)*p1obj)[3], p1obj, entry, count - 1, p2, 0, 0, 0);
}
