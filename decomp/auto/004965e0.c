#include "../decomp.h"

/* sets a once-only init flag then invokes 0x5c387c with 0x4481f0 */
GAME_FN(0x4965e0, CDECLCALL, uint32_t, sub_4965e0, (void)) {
    uint8_t flag = GAME_VAR(uint8_t, StaticInit_Guard);
    if ((flag & 1) == 0) {
        flag = (uint8_t)(flag | 1);
        GAME_VAR(uint8_t, StaticInit_Guard) = flag;
    }
    return CALL(sub_5c387c, 0x4481f0u);
}
