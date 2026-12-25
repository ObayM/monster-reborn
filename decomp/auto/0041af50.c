#include "../decomp.h"

/* forwards a value to a virtual method on the object referenced at this+8 */
GAME_FN(0x41AF50, THISCALL, uint32_t, TextLayoutRef_GetStyle, (uint8_t *self, uint32_t param)) {
    uint8_t *inner = (uint8_t *)FIELD(uint32_t, self, 0x8);
    uint32_t *vtbl = (uint32_t *)FIELD(uint32_t, inner, 0x0);
    return CALL_THIS(vtbl[0x10 / 4], inner, param);
}
