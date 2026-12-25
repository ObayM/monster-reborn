#include "../types/tutorial.h"

/* composite check over the balloon, bust-up and spotlight; the first check forwards the incoming EDX argument */
GAME_FN(0x48d6d0, FASTCALL, uint32_t, Tutorial_IsBusy, (Tutorial *self, uint32_t arg)) {
    uint8_t *sub = (uint8_t *)&self->balloon;
    uint32_t *vtbl = *(uint32_t **)sub;
    if ((uint8_t)CALL_FAST(vtbl[1], sub, arg) != 0) return 1;

    sub = (uint8_t *)&self->bust_up;
    vtbl = *(uint32_t **)sub;
    if ((uint8_t)CALL_FAST(vtbl[1], sub, (uint32_t)vtbl) != 0) return 1;

    sub = (uint8_t *)&self->spotlight;
    vtbl = *(uint32_t **)sub;
    if ((uint8_t)CALL_THIS(vtbl[1], sub) != 0) return 1;

    return 0;
}
