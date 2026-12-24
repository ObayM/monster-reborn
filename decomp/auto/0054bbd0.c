#include "../decomp.h"

/* constructor: sets vtable, initializes COM threading and creates a COM instance into this+4 */
GAME_FN(0x54bbd0, THISCALL, uint32_t, ComHolder_Construct_54bbd0, (uint32_t *self)) {
    FIELD(uint32_t, self, 0x00) = 0x5dcba0;
    CALL_CDECL(0x4955f0);
    if ((int32_t)CALL_STD(GAME_VAR(uint32_t, 0x5da338), 0x5deac0, 0, 1, 0x5dead0, (uint32_t)(self + 1)) < 0) {
        GAME_VAR(uint8_t, 0xa52e90) = 0;
        FIELD(uint32_t, self, 0x04) = 0;
        return (uint32_t)self;
    }
    GAME_VAR(uint8_t, 0xa52e90) = 1;
    return (uint32_t)self;
}
