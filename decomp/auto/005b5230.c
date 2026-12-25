#include "../decomp.h"

GAME_FN(0x5b5230, CDECLCALL, uint32_t, Cpu_WantsShareThePain, (uint8_t *param)) {
    uint32_t bit = param[2] & 1;
    uint32_t count1 = CALL(Field_CountMonsters, 1 - bit);
    uint32_t count2 = CALL(Field_CountMonsters, bit);
    return (int32_t)count1 < (int32_t)count2;
}
