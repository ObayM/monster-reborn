#include "../types/duel.h"

/* Blind Destruction is worth it when the other side has more monsters than we do */
GAME_FN(0x5b1eb0, CDECLCALL, uint32_t, Cpu_WantsBlindDestruction, (Effect *effect)) {
    uint32_t player = effect->player;
    uint32_t theirs = CALL(Field_CountMonsters, player ^ 1);
    uint32_t ours = CALL(Field_CountMonsters, player);
    return (uint32_t)((int32_t)theirs > (int32_t)ours);
}
