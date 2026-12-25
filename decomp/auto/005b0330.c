#include "../decomp.h"

GAME_FN(0x5b0330, CDECLCALL, int32_t, Cpu_SumAttack, (uint32_t a, uint32_t b)) {
    uint32_t buf[3];
    int32_t sum = 0;
    int32_t i = 0;
    do {
        if (a == b) {
            CALL(Monster_CalcStatsTurnedUp, b, i, buf);
        } else {
            CALL(Cpu_GuessStats, b, i, buf);
        }
        sum += (int32_t)buf[1];
        i++;
    } while (i < 5);
    return sum;
}
