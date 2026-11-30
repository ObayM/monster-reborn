#include "../decomp.h"

/* updates a flag/state word pair at 0xa57804/0xa57808 depending on the mode in 0xa55048 */
GAME_FN(0x5a00c0, CDECLCALL, uint32_t, sub_5a00c0, (void)) {
    uint32_t mode = GAME_VAR(uint32_t, 0xa55048);
    uint16_t r = (uint16_t)CALL_CDECL(0x5beeb0);
    if (mode > 0xf) return 0;
    if (mode == 0 || mode == 5 || mode == 10 || mode == 11) {
        if (r == 0) return 0;
    } else if (mode < 12) {
        return 0;
    }
    GAME_VAR(uint16_t, 0xa57808) &= 0xff00;
    uint16_t a = (uint16_t)CALL_CDECL(0x5a0140);
    uint8_t c = GAME_VAR(uint8_t, 0xa57804);
    uint32_t d = ((a != 0) ? 1u : 0u) ^ c;
    GAME_VAR(uint16_t, 0xa57806) = a;
    d &= 1;
    GAME_VAR(uint16_t, 0xa57804) ^= (uint16_t)d;
    return GAME_VAR(uint32_t, 0xa57804) & 1;
}
