#include "../types/duel.h"

/* Just Desserts, 500 life points per monster of the other player */
GAME_FN(0x5b2090, CDECLCALL, uint32_t, Cpu_WantsJustDesserts, (Effect *effect)) {
    uint32_t player = effect->player;
    uint32_t count = CALL(Field_CountMonsters, player ^ 1);
    if ((int32_t)(count * 500) >= (int32_t)PLAYERS[player ^ 1].life) return 1;
    count = CALL(Field_CountMonsters, player ^ 1);
    return (int32_t)count > 1;
}
