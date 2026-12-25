#include "../decomp.h"

GAME_FN(0x5b08b0, CDECLCALL, uint32_t, Cpu_ForecastBattles, (uint32_t arg)) {
    uint32_t r;
    CALL(Cpu_SaveField, arg);
    CALL(Cpu_TurnToAttack, arg);
    r = CALL(Cpu_PlayOutBattles, arg);
    CALL(Cpu_RestoreField, arg);
    return r;
}
