#include "../decomp.h"

/* one-time initializer for the global object at 0x5f33d0, guarded by bit 0 of 0x5f33c8 */
GAME_FN(0x47b790, CDECLCALL, void, InitGlobal_47b790, (void)) {
    uint8_t v = GAME_VAR(uint8_t, 0x5f33c8);
    if ((v & 1) == 0) {
        GAME_VAR(uint8_t, 0x5f33c8) = (uint8_t)(v | 1);
        CALL(SharedRef_Destroy_47c240, (void *)0x5f33d0);
    }
}
