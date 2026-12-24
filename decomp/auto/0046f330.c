#include "../decomp.h"

/* updates a selection index and dispatches several virtual calls */
GAME_FN(0x46f330, THISCALL, uint32_t, sub_46f330, (uint8_t *self, uint32_t arg1, uint32_t arg2))
{
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t *local = (uint32_t *)(frame + 4);

    *local = 1;

    uint32_t obj240 = *(uint32_t *)(self + 0x240);
    uint32_t vtbl240 = *(uint32_t *)obj240;
    CALL_THIS(*(uint32_t *)vtbl240, (uint8_t *)obj240, local);

    uint8_t *self1f0 = self + 0x1f0;
    uint32_t vtbl1f0 = *(uint32_t *)self1f0;
    CALL_THIS(*(uint32_t *)(vtbl1f0 + 8), self1f0, *local, 0xffffffffu);

    uint32_t arr = *(uint32_t *)(self + 0x218);
    uint32_t idx1 = *local;
    uint32_t arg1v = arg1;
    *(uint32_t *)(arr + idx1 * 4) = 0;

    arg2 = *(uint32_t *)(frame + 0x10);
    uint32_t vtblArg = *(uint32_t *)arg1v;
    uint32_t table = *(uint32_t *)(self + 0x250);
    uint32_t idx2 = *local;
    uint32_t computed = *(uint32_t *)(table + idx2 * 8 + 4);
    uint32_t fn = *(uint32_t *)(vtblArg + 0xc);

    return CALL_THIS(fn, (uint8_t *)arg1v, computed, 0xb, arg2, 0, 0, 0);
}
