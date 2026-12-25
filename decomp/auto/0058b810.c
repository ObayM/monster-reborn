#include "../cards.h"

/* Numinous Healer and Attack and Receive */
GAME_FN(0x58b810, CDECLCALL, uint16_t, Run_CountCopiesInGrave, (Effect *effect))
{
    if (effect->negated) return 0;

    switch (KIND(effect->id)) {
    case KIND_NUMINOUS_HEALER:
        CALL(Player_GainLife, effect->player, 1000);
        for (int copy = 0; copy < (int)CALL(Grave_CountKind, effect->player, CALL(Card_Kind, effect->id)); copy++)
            CALL(Player_GainLife, effect->player, 500);
        break;
    case KIND_ATTACK_AND_RECEIVE:
        CALL(Player_TakeDamage, 1 - effect->player, 700);
        for (int copy = 0; copy < (int)CALL(Grave_CountKind, effect->player, CALL(Card_Kind, effect->id)); copy++)
            CALL(Player_TakeDamage, 1 - effect->player, 300);
        break;
    }
    return 0;
}
