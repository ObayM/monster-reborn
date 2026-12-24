#include "../decomp.h"

/* returns 1 if any of bits 0x502 are set in global flags at 0xa54e54 */
GAME_FN(0x5bf1a0, CDECLCALL, uint32_t, Flags_HasAny_5bf1a0, (void)) {
    return (GAME_VAR(uint32_t, 0xa54e54) & 0x502) != 0;
}
