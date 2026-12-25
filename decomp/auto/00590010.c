#include "../types/duel.h"

/* Card of Safe Return: as long as its card is still where the lasting effect lies, its owner draws one */
GAME_FN(0x590010, CDECLCALL, uint16_t, Run_CardOfSafeReturn, (Effect *effect)) {
    uint32_t player = effect->from & 1;
    uint32_t place = effect->from >> 1 & 0x1f;
    if (!effect->negated && effect->part == 1 && PLACE_OF(player, place)->card.id == effect->id)
        CALL(Player_Draw, player, 1);
    return 0;
}
