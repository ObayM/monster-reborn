#include "../decomp.h"

/* returns true when the global state flag at 0x5f3294 equals 1 */
GAME_FN(0x44b970, CDECLCALL, int, sub_44b970, (void)) {
    return (GAME_VAR(uint32_t, 0x5f3294) == 1) ? 1 : 0;
}
