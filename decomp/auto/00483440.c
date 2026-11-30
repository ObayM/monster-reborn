#include "../decomp.h"

/* calls 0x4832c0 with (this+0x34, 1); on failure clears the byte at this+0x31 and returns 0, else returns 1 */
GAME_FN(0x483440, THISCALL, uint32_t, sub_483440, (uint8_t *self)) {
    uint32_t r = CALL_THIS(0x4832c0, self, (uint32_t)(self + 0x34), 1);
    if (r == 0) {
        FIELD(uint8_t, self, 0x31) = 0;
        return 0;
    }
    return 1;
}
