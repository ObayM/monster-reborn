#include "../cards.h"

/* in its owner's standby phase: their five monsters go, and the other player takes damage by their attack added up */
GAME_FN(0x5870c0, CDECLCALL, uint16_t, sub_5870c0, (uint8_t *effect)) {
    if (effect[4] & 4) return 0;
    uint8_t turn = GAME_VAR(uint8_t, Duel_Phase);
    if (((effect[2] ^ turn) & 1) || (turn & 0xe) != 2) {
        uint32_t at = EFFECT_AT(effect);
        CALL(Event_Post, at << 15 | 0x94, at >> 1 & 0x1f, 0, 0);
        return 0;
    }
    uint32_t total = 0;
    for (uint32_t i = 0; i < 5; i++)
        if (ID(PLACE(OWNER(effect), i))) total += CALL(Monster_Attack, OWNER(effect), i);
    CALL(Field_DestroyBy, effect, 0x1f << OWNER(effect) * 16);
    uint32_t damage = CALL(Half_RoundUp, total);
    CALL(Player_TakeDamage, 1 - OWNER(effect), damage);
    return 0;
}
