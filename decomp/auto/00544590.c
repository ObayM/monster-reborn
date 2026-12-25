#include "../decomp.h"

/* marks as initialized and registers callback 0x4481f0 */
GAME_FN(0x544590, CDECLCALL, uint32_t, sub_544590, (void)) {
    uint8_t *flag = &GAME_VAR(uint8_t, StaticInit_Guard);
    if ((*flag & 1) == 0) {
        *flag = (uint8_t)(*flag | 1);
    }
    return CALL(sub_5c387c, 0x4481f0);
}
