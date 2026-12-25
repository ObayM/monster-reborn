#include "../types/duel.h"

/* whether the card lying at a place of the table could answer the cause, tried out in a made-up effect */
GAME_FN(0x57e2b0, CDECLCALL, uint32_t, Chain_CanUseAt,
        (Effect *cause, uint32_t user, uint32_t player, uint32_t place))
{
    const uint8_t *spot = (const uint8_t *)PLACE_OF(player, place);
    Effect trial;
    const uint16_t *cause_words = (const uint16_t *)cause;
    uint16_t *trial_value = (uint16_t *)&trial.value;

    uint16_t word = *(const uint16_t *)spot;
    uint16_t from = (uint16_t)(((user != player) << 13 | (place & 0x1f)) << 1 | (player & 1) | (cause->from & 0xfc0));

    trial.id = word & 0xfff;
    trial.from = from;
    trial.flags = (uint16_t)(Card_Serial(*(const uint32_t *)spot) << 5);
    trial.targets[0] = 0;
    trial.targets[1] = 0;
    trial.targets[2] = 0;
    trial.targets[3] = 0;
    trial.targets[4] = 0;
    trial_value[0] = cause_words[8];
    trial_value[1] = cause_words[9];

    if (spot[6] & 2)
        return CALL(Effect_CanUseFaceUp, &trial, cause);
    return CALL(Effect_CanUseSet, &trial, cause);
}
