#include "../decomp.h"

GAME_FN(0x41c320, THISCALL, uint32_t, sub_41c320, (uint32_t *self, uint32_t arg)) {
    uint32_t a = CALL_THIS(*(uint32_t *)(*(uint32_t *)self + 0x18), self, arg);
    return CALL_THIS(*(uint32_t *)(*(volatile uint32_t *)self + 0x1c), self, arg) | a;
}
