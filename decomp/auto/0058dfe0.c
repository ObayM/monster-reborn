#include "../types/duel.h"

/* Mystic Box: gives control of the second target and destroys the first. */
GAME_FN(0x58dfe0, CDECLCALL, uint16_t, Run_MysticBox, (Effect *effect)) {
    if (effect->negated || effect->target_count != 2) return 0;

    uint32_t spot1 = CALL(Effect_GetTarget, effect, 0);
    uint32_t spot2 = CALL(Effect_GetTarget, effect, 1);
    uint32_t player1 = spot1 & 0xff;
    uint32_t place1 = spot1 >> 8 & 0xff;
    uint32_t player2 = spot2 & 0xff;
    uint32_t place2 = spot2 >> 8 & 0xff;

    if (Ask_RunStep == 0x7f) {
        uint32_t card_id = effect->id;
        uint32_t side = effect->player;
        CALL(Event_AddLink, side, (spot2 & 0xffff0000) | card_id, spot2, (player1 << 8) | LINK_CONTROL_MARK);
        if (CALL(Monster_IgnoresSpells, player2, place2) == 0) {
            uint32_t to_place = place1;
            if (PLACE_OF(player1, place1)->card.id) {
                to_place = CALL(Field_FindFreeZone, player1);
            }
            if ((int32_t)to_place >= 0) {
                uint32_t side2 = effect->player;
                CALL(Place_MoveTo, side2, spot2, ((to_place & 0xff) << 8) | player1);
            }
        }
    } else if (Ask_RunStep == 0x80) {
        if (CALL(Effect_TargetIsThere, effect, 0, 0) != 0
            && CALL(Effect_TargetIsThere, effect, 1, 0) != 0) {
            uint32_t side = effect->player;
            if (player1 != side && player2 == side) {
                CALL(Place_DestroyBy, effect, player1, place1);
                return 0x7f;
            }
        }
    }
    return 0;
}
