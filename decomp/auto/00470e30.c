#include "../decomp.h"

/* returns the game global stored at 0x5f33f8 */
GAME_FN(0x470e30, CDECLCALL, uint32_t, sub_470e30, (void)) {
    return GAME_VAR(uint32_t, 0x5f33f8);
}
