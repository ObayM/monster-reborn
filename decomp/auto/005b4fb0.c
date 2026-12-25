#include "../types/duel.h"

GAME_FN(0x5b4fb0, CDECLCALL, uint32_t, Cpu_WantsMonsterReincarnation, (Effect *effect)) {
    uint32_t kind = CALL(Card_Kind, effect->id, 0);
    return (int32_t)CALL(Selection_Build, effect->player, kind, 0) > 0;
}
