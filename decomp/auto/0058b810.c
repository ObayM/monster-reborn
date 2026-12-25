#include "../cards.h"

/* Numinous Healer and Attack and Receive */
GAME_FN(0x58b810, CDECLCALL, uint16_t, Run_CountCopiesInGrave, (Effect *effect))
{
    if (effect->negated) return 0;

    switch (KIND(effect->id)) {
    case KIND_NUMINOUS_HEALER:
        CALL(Player_GainLife, OWNER(effect), 1000);
        for (int n = 0; n < (int)CALL(Grave_CountKind, OWNER(effect), CALL(Card_Kind, effect->id)); n++)
            CALL(Player_GainLife, OWNER(effect), 500);
        break;
    case KIND_ATTACK_AND_RECEIVE:
        CALL(Player_TakeDamage, 1 - OWNER(effect), 700);
        for (int n = 0; n < (int)CALL(Grave_CountKind, OWNER(effect), CALL(Card_Kind, effect->id)); n++)
            CALL(Player_TakeDamage, 1 - OWNER(effect), 300);
    }
    return 0;
}
