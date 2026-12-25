#include "../types/duel.h"

GAME_FN(0x594780, CDECLCALL, uint32_t, Ask_LevelUp, (Effect *effect, Effect *cause)) {
    if (effect->part == 1) {
        uint32_t attached = CALL(Place_AttachedTo, effect->player, effect->place) & 0xffff;

        CALL(Place_Tribute, effect->player, effect->place);
        CALL(Place_Tribute, attached & 0xff, attached >> 8 & 0xff);
        return 1;
    }

    return CALL(Ask_EquipTarget, effect, cause);
}
