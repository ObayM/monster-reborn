#include "../types/duel.h"

/* Special summons the card the effect names out of the graveyard */
GAME_FN(0x58ceb0, CDECLCALL, uint16_t, Run_TimeMachine, (Effect *effect)) {
    if (effect->negated || !CALL(Field_CountFreeZones, effect->player) ||
        !CALL(Player_CanSpecialSummon, effect->player))
        return 0;

    uint32_t value = effect->value;
    uint32_t spot = CALL(Card_FindLocation, value & 0xff);
    if ((spot >> 8 & 0xff) != PLACE_GRAVE)
        return 0;

    Place *card = (Place *)(uintptr_t)CALL(Card_At, spot & 0xff, PLACE_GRAVE, spot >> 16);
    CALL(Summon_Special, value >> 8 & 1, card, 1, value >> 13 & 1, 0x20, PLACE_GRAVE, spot & 0xff);
    return 0;
}
