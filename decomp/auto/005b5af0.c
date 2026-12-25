#include "../types/duel.h"

GAME_FN(0x5b5af0, CDECLCALL, uint32_t, Cpu_WantsCannonSoldier, (Effect *effect)) {
    uint32_t player = effect->player;
    uint32_t count = CALL(Field_CountMonsters, player);
    if ((int32_t)PLAYER_OF(player ^ 1)->life <= (int32_t)(count * 500))
        return 1;
    return (int32_t)CALL(Cpu_PickCheapTribute, player, -1, 0) >= 0;
}
