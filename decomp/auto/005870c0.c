#include "../types/events.h"

/* Jigen Bakudan: outside the first main phase of its owner's turn it only leaves the field; otherwise
 * it destroys the owner's monsters and the other player takes half their total attack as damage */
GAME_FN(0x5870c0, CDECLCALL, uint16_t, Run_JigenBakudan, (Effect *effect)) {
    if (effect->negated) return 0;
    uint8_t turn = Duel_Phase;
    if ((effect->player ^ turn) & 1 || (turn & 0xe) != 2) {
        CALL(Event_Post, ((uint32_t)effect->from << 15) | EVENT_SET_EFFECT_READY, effect->place, 0, 0);
        return 0;
    }

    uint32_t total = 0;
    for (uint32_t place = 0; place < 5; place++)
        if (PLACE_OF(effect->player, place)->card.id) total += CALL(Monster_Attack, effect->player, place);
    CALL(Field_DestroyBy, effect, 0x1f << effect->player * 16);
    uint32_t damage = CALL(Half_RoundUp, total);
    CALL(Player_TakeDamage, 1 - effect->player, damage);
    return 0;
}
