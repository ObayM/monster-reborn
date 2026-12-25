#include "../decomp.h"

/* play the battle phase out in thought and say what it's worth */
GAME_FN(0x5b08b0, CDECLCALL, uint32_t, Cpu_ForecastBattles, (uint32_t side)) {
    uint32_t worth;
    CALL(Cpu_SaveField, side);
    CALL(Cpu_TurnToAttack, side);
    worth = CALL(Cpu_PlayOutBattles, side);
    CALL(Cpu_RestoreField, side);
    return worth;
}
