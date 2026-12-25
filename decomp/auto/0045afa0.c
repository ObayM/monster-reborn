#include "../decomp.h"

GAME_FN(0x45afa0, THISCALL, uint32_t, Holder_SetColor, (uint8_t *self, uint32_t a1, uint32_t a2, uint32_t a3)) {
    uint32_t target = FIELD(uint32_t, self, 0x8);
    return CALL(Canvas_SetKeyColor, (void *)target, a1, a2, a3);
}
