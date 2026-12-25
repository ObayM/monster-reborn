#include "../decomp.h"

/* extracts bits 20..24 of a value produced by the helper at CardProp_Get */
GAME_FN(0x4025d0, CDECLCALL, uint32_t, Bits_Get20, (uint32_t value)) {
    uint32_t u = CALL(CardProp_Get, value);
    return (u >> 0x14) & 0x1f;
}
