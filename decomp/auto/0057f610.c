#include "../types/duel.h"

/* the effect can be used when the chosen player still has cards in the deck (the deck count is the
 * high byte of the word this reads, so the compare is on the whole word) */
GAME_FN(0x57f610, CDECLCALL, uint32_t, CanUse_BigEye, (Effect *effect)) {
    uint32_t player = FIELD(uint8_t, effect, 2) & 1;
    uint16_t counts = ((uint16_t *)ADDR(Player_HandCount))[player * 0x6a2];
    return (counts & 0xff00) != 0;
}
