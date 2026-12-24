#include "../decomp.h"

/* adjustor thunk: subtracts the offset stored just before the object from 'this', then tail-jumps to 0x490b20 */
GAME_FN(0x490b10, THISCALL, uint32_t, sub_490b10, (uint8_t *self)) {
    uint32_t delta = *(uint32_t *)(self - 4);
    return CALL_THIS(0x490b20, (uint8_t *)((uint32_t)self - delta));
}
