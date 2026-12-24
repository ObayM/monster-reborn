#include "../decomp.h"

/* marks a global flag and invokes a cleanup/init routine with a function pointer */
GAME_FN(0x444460, CDECLCALL, uint32_t, sub_444460, (void)) {
    uint8_t cl = GAME_VAR(uint8_t, 0xa585a8);
    if ((cl & 1) == 0) {
        GAME_VAR(uint8_t, 0xa585a8) = cl | 1;
    }
    return CALL_CDECL(0x5c387c, 0x4481f0);
}
