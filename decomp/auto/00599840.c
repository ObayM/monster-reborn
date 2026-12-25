#include "../decomp.h"

GAME_FN(0x599840, CDECLCALL, uint32_t, Ritual_LevelsLeft, (void)) {
    return (uint32_t)GAME_VAR(uint16_t, ADDR(Ask_RunStep)) >> 8;
}
