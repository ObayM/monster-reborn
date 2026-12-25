#include "../cards.h"

/* Sends the card back to its owner's deck and shuffles it. */
GAME_FN(0x58ecd0, CDECLCALL, uint16_t, Run_MaskOfRemnants, (Effect *effect))
{
    if (effect->negated) return 0;
    CALL(Place_ReturnToDeckBy, effect, effect->player, effect->place);
    send_message(effect->from << 15 | EVENT_SHUFFLE_DECK, 1, 0, 0);
    return 0;
}
