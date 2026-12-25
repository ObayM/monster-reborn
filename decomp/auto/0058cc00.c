#include "../types/battle.h"

/* DD Warrior Lady: after the fight both she and the monster she battled are sent away. */
GAME_FN(0x58cc00, CDECLCALL, uint32_t, Run_DDWarriorLady, (Effect *effect)) {
    uint32_t result = 0;

    for (uint32_t side = 0; side < 2; side++) {
        Fighter *fighter = &BATTLE.fighters[DUEL.phase.player ^ side];

        if (fighter->is_destroyed) {
            result = CALL(Fighter_BanishBy, effect, side, 0);
        } else {
            uint32_t player = fighter->player;
            uint32_t place = fighter->place;
            uint32_t serial = fighter->serial;

            if (Card_Serial(PLACE_OF(player, place)->card.word) == serial)
                result = CALL(Place_BanishBy, effect, player, place, 0);
            else
                result = serial;
        }
    }

    return result & 0xffff0000;
}
