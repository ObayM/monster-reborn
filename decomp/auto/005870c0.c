#include "../cards.h"

/* Jigen Bakudan: outside the first main phase of its owner's turn it only leaves the field; otherwise
 * it destroys the owner's monsters and the other player takes half their total attack as damage */
GAME_FN(0x5870c0, CDECLCALL, uint16_t, Run_JigenBakudan, (uint8_t *effect)) {
    if (effect[4] & 4) return 0;
    uint8_t turn = Duel_Phase;
    if (((effect[2] ^ turn) & 1) || (turn & 0xe) != 2) {
        uint32_t at = EFFECT_AT(effect);
        CALL(Event_Post, at << 15 | 0x94, at >> 1 & 0x1f, 0, 0);
        return 0;
    }
    uint32_t total = 0;
    for (uint32_t place = 0; place < 5; place++)
        if (ID(PLACE(OWNER(effect), place))) total += CALL(Monster_Attack, OWNER(effect), place);
    CALL(Field_DestroyBy, effect, 0x1f << OWNER(effect) * 16);
    uint32_t damage = CALL(Half_RoundUp, total);
    CALL(Player_TakeDamage, 1 - OWNER(effect), damage);
    return 0;
}
