#include "../decomp.h"

/* returns the embedded sub-object at this+0x114 (or NULL if inactive), refreshing its contents first */
GAME_FN(0x54cc70, THISCALL, uint32_t *, Movie_GetFrameSurface, (uint8_t *self)) {
    uint32_t vtbl, obj, obj_vtbl, fn, res;

    if (*(uint8_t *)(self + 0x194) == 0) {
        return (uint32_t *)0;
    }
    vtbl = *(uint32_t *)self;
    if ((uint8_t)CALL_THIS(*(uint32_t *)(vtbl + 0x1c), self) != 0) {
        obj = *(uint32_t *)(self + 0x1b8);
        obj_vtbl = *(uint32_t *)obj;
        fn = *(uint32_t *)(obj_vtbl + 0x18);
        res = CALL_THIS(fn, obj_vtbl, obj, 0, 0, 0, 0);
        if (res == 0x40003) {
            CALL_THIS(*(uint32_t *)(*(uint32_t *)self + 0x14), self);
            return (uint32_t *)(self + 0x114);
        }
        CALL(Surface_CopyTo32Bit, self + 0x14, self + 0x114, 0, 0, 0, 0, 0);
    }
    return (uint32_t *)(self + 0x114);
}
