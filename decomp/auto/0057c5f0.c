#include "../types/events.h"

/* marks the card's own place, so its effect can only be used once per turn */
GAME_FN(0x57c5f0, CDECLCALL, uint32_t, Cost_OncePerTurn, (Effect *effect)) {
    if ((effect->from & 0x3000) == 0x2000)
        return 1;

    uint32_t location = CALL(Card_FindLocation, (uint8_t)effect->value);

    if ((effect->from & 1) != (location & 0xff))
        return 1;
    uint32_t place = (effect->from >> 1) & 0x1f;
    if (place != ((location >> 8) & 0xff))
        return 1;

    CALL(Event_Post, effect->from << 15 | EVENT_SET_EFFECT_READY, place, 0, location >> 16);
    return 1;
}
