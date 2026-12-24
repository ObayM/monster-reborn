#include "../decomp.h"

/* checks something on the object; on failure sets a flag byte and returns 0 */
GAME_FN(0x483460, THISCALL, uint32_t, sub_483460, (uint32_t *self, uint32_t arg)) {
    uint32_t r = CALL_THIS(0x4832c0, self, arg, 0);
    if (r == 0) {
        *(uint8_t *)((uint8_t *)self + 0x31) = 1;
        return 0;
    }
    return 1;
}
