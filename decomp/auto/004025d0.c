#include "../decomp.h"

/* 1 to 0x14 a monster's race, 0x15 trap, 0x16 spell, 0x17 and 0x18 god cards */
GAME_FN(0x4025d0, CDECLCALL, uint32_t, Card_Type, (uint32_t value)) {
    uint32_t u = CALL(CardProp_Get, value);
    return (u >> 0x14) & 0x1f;
}
