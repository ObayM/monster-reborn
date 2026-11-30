#include "../decomp.h"

/* closes the handle stored at +0xc (if any) and clears the flag byte at +4 */
GAME_FN(0x5650b0, THISCALL, void, Handle_Close_5650b0, (uint8_t *self)) {
    if (FIELD(uint32_t, self, 0xc) != 0) {
        CALL_STD(GAME_VAR(uint32_t, 0x5da1c0), FIELD(uint32_t, self, 0xc));
        FIELD(uint32_t, self, 0xc) = 0;
    }
    FIELD(uint8_t, self, 4) = 0;
}
