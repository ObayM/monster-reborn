#include "../types/duel.h"

/* Snatch Steal: tie the equip link to the monster it steals, or let the card go to the graveyard */
GAME_FN(0x5899a0, CDECLCALL, uint16_t, Run_SnatchSteal, (Effect *effect)) {
    if (PLACE_OF(effect->player, effect->place)->card.id != effect->id)
        return 0;

    Effect *self = effect;
    uint32_t *out = (uint32_t *)&effect;    /* the looked-up spot lands in the argument slot */
    if (CALL(Effect_TargetIsThere, self, 0, out) == 0)
        return 0;

    uint16_t from = self->from;     /* read again, the call may have changed it */
    uint32_t spot = *out;
    uint32_t target_player = spot & 0xff;
    uint32_t target_place = (spot >> 8) & 0xff;

    if (target_player == (from & 1)) {
        FIELD(uint8_t, self, 4) |= 8;   /* to_grave: the card goes to the graveyard */
        return 0;
    }

    Place *target = PLACE_OF(target_player, target_place);
    if (target->card.id == 0 || !target->face_up) {
        FIELD(uint8_t, self, 4) |= 8;
        return 0;
    }

    CALL(Place_LinkEquip, from & 1, TABLE_SPOT(from & 1, (from >> 1) & 0x1f), spot & 0xffff);
    return 0;
}
