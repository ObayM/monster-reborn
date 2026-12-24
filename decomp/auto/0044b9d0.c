#include "../decomp.h"

/* stores a value into a global */
GAME_FN(0x44b9d0, CDECLCALL, uint32_t, SetGlobal_44b9d0, (uint32_t v)) {
    GAME_VAR(uint32_t, 0x5f3290) = v;
    return v;
}
