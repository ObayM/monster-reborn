#include "../types/duel.h"

/* whether the equip card can be used on that monster */
GAME_FN(0x57a470, CDECLCALL, uint32_t, Target_Equip, (Effect *effect, uint32_t target)) {
    uint32_t player = target & 0xff;
    uint32_t place = (target >> 8) & 0xff;

    if (CALL(Equip_FitsMonster, effect, target) == 0) {
        return 0;
    }
    return CALL(Place_CanBeTargeted, player, place) != 0;
}
