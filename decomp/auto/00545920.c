#include "../decomp.h"

/* sets a one-time flag byte and invokes sub_5c387c with 0x4481f0 */
GAME_FN(0x545920, CDECLCALL, int32_t, sub_545920, (void)) {
    uint8_t cl = GAME_VAR(uint8_t, StaticInit_Guard);
    if ((cl & 1) == 0) {
        cl |= 1;
        GAME_VAR(uint8_t, StaticInit_Guard) = cl;
    }
    return (int32_t)CALL(sub_5c387c, 0x4481f0);
}
