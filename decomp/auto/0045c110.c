#include "../decomp.h"

/* one-time registration of a static two-element array of 16-byte objects for destruction */
GAME_FN(0x45c110, CDECLCALL, void, RegisterStaticArrayDtor_45c110, (void)) {
    uint8_t flags = GAME_VAR(uint8_t, 0x5f32a0);
    if ((flags & 1) == 0) {
        GAME_VAR(uint8_t, 0x5f32a0) = (uint8_t)(flags | 1);
        CALL(VectorDtorIterator_5c3c2d, 0x5f32a8u, 0x10u, 0x2u, AT_Buffer_Free_45b9f0);
    }
}
