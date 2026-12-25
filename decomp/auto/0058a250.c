#include "../cards.h"

/* Eye of Truth: if the card it is attached to is still in its place, change a flag of it and post that it happened */
GAME_FN(0x58a250, CDECLCALL, uint16_t, Run_EyeOfTruth, (Effect *effect)) {
    if (effect->negated)
        return 0;

    uint32_t player = effect->player;
    uint32_t place = effect->place;
    uint32_t card = GAME_VAR(uint32_t, ADDR(Place_Card) + place * 0x90 + player * 0xd44);

    if ((card & 0xfff) == effect->id) {
        uint32_t result = CALL(Place_ChangeFlag, player, place, 1u, 0u);
        uint32_t from = effect->from;
        uint32_t message = (result & 0xffff0000u) | KIND_SKULL_FLAME | ((from & 1u) << 15);
        CALL(Event_Post, message, KIND_WOLF, 0u, 0u);
    }
    return 0;
}
