#include "../decomp.h"

/* one-time registration of a static two-element array of 16-byte objects for destruction */
GAME_FN(0x45c110, CDECLCALL, void, Hand_DestroyPositions, (void)) {
    uint8_t flags = GAME_VAR(uint8_t, 0x5f32a0);
    if ((flags & 1) == 0) {
        GAME_VAR(uint8_t, 0x5f32a0) = (uint8_t)(flags | 1);
        CALL(Array_DestructEach, 0x5f32a8u, 0x10u, 0x2u, AT_Vector_Free);
    }
}
