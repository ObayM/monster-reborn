#include "../decomp.h"

/* extracts bits 20..24 of a value produced by the helper at 0x4025f0 */
GAME_FN(0x4025d0, CDECLCALL, uint32_t, Bits_Get20_4025d0, (uint32_t value)) {
    uint32_t u = CALL_CDECL(0x4025f0, value);
    return (u >> 0x14) & 0x1f;
}
