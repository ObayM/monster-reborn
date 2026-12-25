#include "../decomp.h"

/* Back to waiting for an attacker to be picked. */
GAME_FN(0x413ad0, THISCALL, void, AttackDisplay_ClearPick, (void *self)) {
    void *obj = GAME_VAR(void *, ADDR(AttackDisplay_Instance));
    FIELD(uint32_t, obj, 0x10) = 1;
    FIELD(uint32_t, obj, 0x14) = 0;
    FIELD(uint32_t, obj, 0x24) = 0xffffffff;
    FIELD(uint32_t, obj, 0x1c) = 0xffffffff;
}
