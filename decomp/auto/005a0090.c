#include "../decomp.h"

/* if helper returns 0, clear flag bit in 0xa57804, low byte of 0xa57808, and word at 0xa57806 */
GAME_FN(0x5a0090, CDECLCALL, void, sub_5a0090_5a0090, (void)) {
    uint32_t r = CALL_CDECL(0x5a00c0);
    if (r == 0) {
        GAME_VAR(uint16_t, 0xa57804) &= 0xfffe;
        GAME_VAR(uint16_t, 0xa57808) &= 0xff00;
        GAME_VAR(uint16_t, 0xa57806) = 0;
    }
}
