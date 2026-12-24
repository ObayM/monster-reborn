#include "../decomp.h"

/* clears a global 32-bit flag/state variable */
GAME_FN(0x54a1c0, CDECLCALL, void, sub_54a1c0, (void)) {
    GAME_VAR(uint32_t, 0xa52e64) = 0;
}
