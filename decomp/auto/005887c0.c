#include "../types/duel.h"

/* the draw itself: the card's kind says how many, Pot of Greed two, Skelegel and Jar of Greed one */
GAME_FN(0x5887c0, CDECLCALL, uint32_t, Run_DrawCards, (Effect *effect)) {
    uint32_t player = effect->targets[0] & 1;
    if (effect->negated)
        return (uint32_t)effect & 0xffff0000;

    uint32_t count = 0;
    uint16_t kind = (uint16_t)CALL(Card_Kind, effect->id);
    if (kind == KIND_SKELENGEL || kind == KIND_JAR_OF_GREED)
        count = 1;
    else if (kind == KIND_POT_OF_GREED)
        count = 2;

    return CALL(Player_Draw, player, count) & 0xffff0000;
}
