#include "../types/duel.h"

GAME_FN(0x592a90, CDECLCALL, uint32_t, Effect_AddTarget, (Effect *effect, uint32_t player, uint32_t place)) {
    if (effect->player == SEATS.viewer)
        CALL(Sound_PlayMenu, 1);

    int32_t p = (int32_t)place;
    int32_t row = p / 5;
    int32_t column = p % 5;

    uint32_t target = ((uint32_t)(uint8_t)column << 8) | (uint8_t)((uint32_t)row * 5u);
    uint32_t from = ((uint32_t)row & 0xffff0000u) |
                    (((uint32_t)effect->from << 15) & 0xffffu) | 8u;

    CALL(Event_Post, from, player, target, 0);
    return CALL(Effect_PushPlace, effect, player, place);
}
