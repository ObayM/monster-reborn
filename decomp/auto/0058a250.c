#include "../types/events.h"

/* Eye of Truth: if the card it is attached to is still in its place, change a flag of it and post that it happened */
GAME_FN(0x58a250, CDECLCALL, uint16_t, Run_EyeOfTruth, (Effect *effect)) {
    if (effect->negated)
        return 0;

    Place *place = PLACE_OF(effect->player, effect->place);

    if (place->card.id == effect->id) {
        uint32_t result = CALL(Place_ChangeFlag, effect->player, effect->place, PLACE_FLAG_IN_USE, 0);
        uint32_t message = (result & 0xffff0000u) | EVENT_OF(effect->player, KIND_SKULL_FLAME);
        CALL(Event_Post, message, KIND_WOLF, 0u, 0u);
    }
    return 0;
}
