#include "../decomp.h"

/* marks the module initialized and registers callback 0x4481f0 */
GAME_FN(0x547670, CDECLCALL, uint32_t, sub_547670, (void)) {
    if ((StaticInit_Guard & 1) == 0) {
        StaticInit_Guard |= 1;
    }
    return CALL(sub_5c387c, 0x4481f0);
}
