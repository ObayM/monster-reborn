#include "../decomp.h"

/* 1 when the opponent has a monster on the table */
GAME_FN(0x5b1d30, CDECLCALL, uint32_t, Cpu_WantsMichizure, (uint8_t *p))
{
    return (int32_t)CALL(Field_CountMonsters, 1 - (p[2] & 1)) > 0;
}
