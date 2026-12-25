#include "../decomp.h"

GAME_FN(0x5b48d0, CDECLCALL, uint32_t, Cpu_WantsLifeChange, (uint8_t *param)) {
    uint32_t flag = FIELD(uint8_t, param, 2) & 1;
    return CALL(Cpu_CheckRapidFireMagician, flag);
}
