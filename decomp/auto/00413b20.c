#include "../decomp.h"

/* sets a field of a global object to 3 */
GAME_FN(0x413b20, CDECLCALL, void, sub_413b20, (void)) {
    FIELD(uint32_t, GAME_VAR(uint32_t, 0x5f2fc4), 0x10) = 3;
}
