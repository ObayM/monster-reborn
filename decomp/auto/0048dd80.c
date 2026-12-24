#include "../decomp.h"

/* Initializes the tutorial menu state and resets the active tutorial flag */
GAME_FN(0x48dd80, THISCALL, uint32_t, Tutorial_Reset_48dd80, (uint8_t *self)) {
    uint32_t obj = *(uint32_t *)(self + 0xc);
    CALL_THIS(0x5664f0, (char *)(obj + 0x410));

    obj = *(uint32_t *)(self + 0xc);
    uint32_t vtbl = *(uint32_t *)(obj + 0x248);
    CALL_THIS(*(uint32_t *)(vtbl + 0x18), (void *)(obj + 0x248));

    CALL_THIS(0x413db0, (uint32_t *)(self + 0x1c), (uint32_t)0x5ec888);
    uint32_t result = CALL_THIS(0x48cbd0, (void *)(self + 0x16c), 0);

    GAME_VAR(uint32_t, 0x5f2fb4) = 0;
    return result;
}
