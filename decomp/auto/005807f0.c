#include "../types/duel.h"

/* banishing from the graveyard: Kycoo can forbid it, and Spirit Elimination asks for a monster on the table besides */
GAME_FN(0x5807f0, CDECLCALL, uint32_t, CanUse_BanishFromGrave, (Effect *effect)) {
    if (CALL(Player_CanBanishGrave, effect->player) == 0)
        return 0;

    if (CALL(Player_HasMark, effect->player, KIND_SPIRIT_ELIMINATION) != 0)
        return (int32_t)CALL(Field_CountMonsters, effect->player) > 0;

    uint32_t kind = CALL(Card_Kind, effect->id, 0);
    return (int32_t)CALL(Selection_Build, effect->player, kind, 0) > 0;
}
