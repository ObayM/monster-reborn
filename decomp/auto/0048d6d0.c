#include "../decomp.h"

/* composite validity check over three sub-objects; the first check forwards the incoming EDX argument */
GAME_FN(0x48d6d0, FASTCALL, uint32_t, Tutorial_IsBusy, (uint8_t *self, uint32_t arg)) {
    uint8_t *sub;
    uint32_t *vtbl;

    sub = self + 0x160;
    vtbl = *(uint32_t **)sub;
    if ((uint8_t)CALL_FAST(vtbl[1], sub, arg) != 0) return 1;

    sub = self + 0xac;
    vtbl = *(uint32_t **)sub;
    if ((uint8_t)CALL_FAST(vtbl[1], sub, (uint32_t)vtbl) != 0) return 1;

    sub = self + 0x224;
    vtbl = *(uint32_t **)sub;
    if ((uint8_t)CALL_THIS(vtbl[1], sub) != 0) return 1;

    return 0;
}
