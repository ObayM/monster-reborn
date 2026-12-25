#include "../decomp.h"

GAME_FN(0x5b5060, CDECLCALL, uint32_t, Cpu_WantsDarkHole, (uint8_t *param)) {
    uint32_t flag = param[2] & 1;

    if (CALL(Cpu_WouldLoseNextTurn, flag) != 0) {
        return 1;
    }

    flag = param[2] & 1;
    return (int32_t)CALL(Cpu_CompareFields, flag) < 0;
}
