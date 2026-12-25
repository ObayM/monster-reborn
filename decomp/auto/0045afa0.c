#include "../decomp.h"

GAME_FN(0x45afa0, THISCALL, uint32_t, Holder_SetColor, (uint8_t *holder, uint32_t a1, uint32_t a2, uint32_t a3)) {
    return CALL(Canvas_SetKeyColor, FIELD(void *, holder, 8), a1, a2, a3);
}
