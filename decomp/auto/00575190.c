#include "../types/duel.h"

GAME_FN(0x575190, CDECLCALL, uint32_t, Monster_SwitchPositionBy,
        (uint32_t side, int32_t idx, uint32_t face_up, uint32_t allow_flip, uint32_t kind)) {
    if ((uint16_t)CALL(Card_Type, kind) == TYPE_SPELL && CALL(Monster_IgnoresSpells, side, idx) != 0) {
        return 0;
    }
    return CALL(Monster_SwitchPosition, side, idx, face_up, allow_flip, 0);
}
