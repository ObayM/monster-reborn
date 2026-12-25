#include "../types/duel.h"

GAME_FN(0x5b4e30, CDECLCALL, uint32_t, Cpu_WantsGroundCollapse, (Effect *effect)) {
    return (int32_t)CALL(Field_CountFreeZones, 1 - effect->player) >= 2;
}
