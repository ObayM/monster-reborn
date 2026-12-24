#include "../decomp.h"

GAME_FN(0x57f610, CDECLCALL, uint32_t, IsFlagSet_57f610, (uint8_t *param)) {
    uint32_t index = ((uint32_t)param[2]) & 1;
    uint16_t value = ((uint16_t *)0xa55d68)[index * 0x6a2];
    return (value & 0xff00) != 0;
}
