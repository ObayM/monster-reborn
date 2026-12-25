#include "../types/duel.h"

GAME_FN(0x581f40, CDECLCALL, uint32_t, CanUse_ThousandKnives, (Effect *effect)) {
    uint32_t player = effect->player;

    if (CALL(Field_CountMonstersIf, 1 - player, 0, 0) == 0)
        return 0;
    if ((int32_t)CALL(Field_CountActive, player, KIND_DARK_MAGICIAN) > 0)
        return 1;
    if ((int32_t)CALL(Field_CountActive, player, KIND_SKILLED_DARK_MAGICIAN) > 0)
        return 1;
    return (int32_t)CALL(Field_CountActive, player, KIND_DARK_ERADICATOR_WARLOCK) > 0;
}
