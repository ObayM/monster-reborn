#include "../decomp.h"

/* adjusts this by the value stored immediately before it and tail-calls Timer_GetMs_491ea0 */
GAME_FN(0x491e90, THISCALL, uint32_t, sub_491e90, (uint8_t *self)) {
    return CALL(Timer_GetMs_491ea0, self - *(int32_t *)(self - 4));
}
