#include "../types/duel.h"

GAME_FN(0x5b5bf0, CDECLCALL, int32_t, Cpu_WantsCrimsonSentry, (Effect *effect)) {
    if ((int32_t)CALL(Field_CountMonsters, effect->player) < 2)
        return 0;
    if ((int32_t)CALL(Cpu_PickCard, effect->player, effect->id, 0) < 0)
        return 0;

    uint32_t picked = *(uint32_t *)CALL(Table_GetEntry) & 0xfff;
    if (!CALL(Card_IsEffectMonster, picked))
        return 0;
    return picked != effect->id;
}
