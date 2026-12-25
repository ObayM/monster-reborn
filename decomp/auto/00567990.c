#include "../types/duel.h"

GAME_FN(0x567990, CDECLCALL, uint32_t, Card_IsEffectMonster, (uint32_t card)) {
    if ((uint16_t)CALL(Card_Type, card) >= TYPE_TRAP) return 0;
    uint32_t is_effect = (uint16_t)CALL(Card_Frame, card) == 1;
    uint32_t kind = CALL(Card_Kind, card) & 0xffff;
    if (kind == KIND_RELINQUISHED || kind == KIND_DRILLAGO ||
        kind == KIND_CHIMERA_THE_FLYING_MYTHICAL_BEAST || kind == KIND_THOUSAND_EYES_RESTRICT ||
        kind == KIND_THE_LAST_WARRIOR_FROM_ANOTHER_PLANET)
        is_effect = 1;
    return is_effect;
}
