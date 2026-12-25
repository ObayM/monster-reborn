#include "../types/duel.h"

GAME_FN(0x5b5100, CDECLCALL, uint32_t, Cpu_WantsFinalDestiny, (Effect *effect)) {
    return (int32_t)CALL(Cpu_CompareFields, effect->player) < 0;
}
