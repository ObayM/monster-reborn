#include "../decomp.h"

/* returns the high 16 bits of the input pointer, or of sub_5798f0's result when flag bit 2 is unset */
GAME_FN(0x586b10, CDECLCALL, uint32_t, sub_586b10_586b10, (uint32_t param)) {
    uint32_t eax = param;
    if ((*(uint8_t *)(param + 4) & 4) == 0) {
        eax = CALL_CDECL(0x5798f0, 0x14, 1);
    }
    eax &= 0xffff0000u;
    return eax;
}
