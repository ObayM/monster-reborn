#include "../types/duel.h"

/* asks which cards to discard as a cost */
GAME_FN(0x5bce00, CDECLCALL, uint32_t, Question_DiscardCost, (uint32_t player, uint32_t count, uint32_t flag1, uint32_t flag2))
{
    int32_t fragrance = (int32_t)CALL(Field_CountActiveBoth, KIND_ANTI_SPELL_FRAGRANCE);
    uint32_t flags = flag1 ? 1u : 0u;
    if (fragrance > 0) flags |= 4u;
    if (flag2) flags |= 8u;
    return CALL(Question_Ask, player, QUESTION_DISCARD_COST, count, flags | 0x10u);
}
