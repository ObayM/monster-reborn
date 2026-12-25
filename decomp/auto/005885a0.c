#include "../cards.h"

/* destroys the effect's first target when a face-up trap lies there */
GAME_FN(0x5885a0, CDECLCALL, uint16_t, Run_RemoveTrap, (Effect *effect)) {
    if ((FIELD(uint8_t, effect, 4) & 4) != 0) {   /* negated */
        return 0;
    }

    Effect *effect_card = effect;
    uint32_t *out = (uint32_t *)&effect;   /* the looked-up value lands in the argument slot */
    int32_t found = (int32_t)CALL(Effect_TargetIsThere, effect_card, 0, out);
    if (found == 0) {
        return 0;
    }

    uint32_t target = *out;
    uint32_t player = target & 0xff;
    uint32_t place = (target >> 8) & 0xff;
    uint32_t owner = target & 1;

    uint32_t offset = place * 0x90 + owner * 0xd44;
    uint8_t *table = (uint8_t *)&GAME_VAR(uint8_t, ADDR(Place_Card));

    uint32_t id = (uint32_t)*(uint16_t *)(table + offset) & 0xfff;
    if (id == 0) {
        return 0;
    }

    uint32_t type = CALL(Card_Type, id);
    if ((type & 0xffff) != TYPE_TRAP) {
        return 0;
    }

    if ((table[offset + 6] & 2) == 0) {   /* face down */
        return 0;
    }

    CALL(Place_DestroyBy, effect_card, player, place);
    return 0;
}
