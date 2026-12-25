#include "../types/duel.h"

/* The computer wants Share the Pain when the other side has more monsters than it does. */
GAME_FN(0x5b5230, CDECLCALL, uint32_t, Cpu_WantsShareThePain, (Effect *effect)) {
    uint32_t player = effect->player;
    int32_t other_count = (int32_t)CALL(Field_CountMonsters, 1 - player);
    int32_t own_count = (int32_t)CALL(Field_CountMonsters, player);
    return other_count < own_count;
}
