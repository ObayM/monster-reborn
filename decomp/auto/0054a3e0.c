#include "../decomp.h"

/* invokes the method on global object 0xa52e70 with two adjacent stack-byte output parameters */
GAME_FN(0x54a3e0, CDECLCALL, uint32_t, sub_54a3e0, (void)) {
    uint32_t slot = ORIG_STACK(uint32_t, 0x0);
    uint8_t *bytes = (uint8_t *)&slot;
    return CALL_THIS(0x54a4a0, (uint8_t *)0xa52e70, bytes + 3, bytes + 2);
}
