#include "../decomp.h"

/* computes (scale * param) / 1000 and forwards it to a stdcall method on the object at self+0x04 */
GAME_FN(0x55edb0, THISCALL, uint32_t, Sound_SetProgress, (void *self, uint32_t param_2)) {
    void *obj = FIELD(void *, self, 0x04);
    if (obj == 0) return 0xffffffff;
    uint32_t scale = FIELD(uint32_t, self, 0x20);
    if (scale == 0) return 0xffffffff;
    uint32_t prod = scale * param_2;
    uint32_t q = (uint32_t)(((uint64_t)prod * 0x10624dd3ULL) >> 38);
    uint32_t vtbl = *(uint32_t *)obj;
    uint32_t fn = *(uint32_t *)(vtbl + 0x34);
    return CALL_STD(fn, obj, q);
}
