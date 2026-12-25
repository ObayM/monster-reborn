#include "../decomp.h"

GAME_FN(0x56f690, CDECLCALL, uint32_t, Monster_Attack, (uint32_t a, uint32_t b)) {
    uint32_t buf[3];
    CALL(Monster_CalcStats, a, b, buf);
    return buf[1];
}
