#include "../types/duel.h"

/* whether the card behind effect can answer the card behind cause */
GAME_FN(0x580960, CDECLCALL, uint32_t, CanUse_AgainstEffect, (Effect *effect, Effect *cause, uint32_t mode))
{
    uint16_t cause_flags;
    uint16_t kind;
    uint32_t which;

    if (mode != 0)
        return 0;
    if (cause == NULL)
        return 0;

    cause_flags = cause->from;
    if ((uint32_t)(cause_flags & 0x3e) > 0x14)          /* the card is not in a place on the table */
        return 0;
    if ((cause_flags & 0x3000) != 0)                    /* only the card itself, not a lasting or going effect */
        return 0;

    if ((uint16_t)CALL(Card_Kind, cause->id) == KIND_SPIRITUALISM)
        return 0;

    kind = (uint16_t)CALL(Card_Kind, effect->id);

    if (kind > KIND_GRYPHON_WING) {
        if (kind > KIND_BREAKER_THE_MAGICAL_WARRIOR) {
            if (kind != KIND_RIRYOKU_FIELD)
                return 0;
            if ((uint16_t)CALL(Card_Type, cause->id) != TYPE_SPELL)
                return 0;
            return CALL(Effect_TargetsMonster, cause) != 0;
        }

        if (kind == KIND_BREAKER_THE_MAGICAL_WARRIOR) {
            /* Breaker destroys the spell of the other player while it is their turn */
            uint16_t effect_flags = effect->from;
            uint32_t effect_user = ((uint32_t)(effect_flags >> 14) & 1) ^ ((uint32_t)effect_flags & 1);
            uint16_t cause_flags;
            uint32_t cause_user;

            if ((uint32_t)(Duel_Phase & 1) != 1 - effect_user)
                return 0;

            cause_flags = cause->from;
            cause_user = ((uint32_t)(cause_flags >> 14) & 1) ^ ((uint32_t)cause_flags & 1);
            if (cause_user == effect_user)
                return 0;

            if ((uint16_t)CALL(Card_Type, cause->id) != TYPE_SPELL)
                return 0;

            effect_flags = effect->from;                /* read again, the calls may have changed it */
            return CALL(Place_CanTribute,
                        ((uint32_t)(effect_flags >> 14) & 1) ^ ((uint32_t)effect_flags & 1),
                        (uint32_t)(effect_flags & 1),
                        (uint32_t)((effect_flags >> 1) & 0x1f));
        }

        if (kind == KIND_MYSTICAL_REFPANEL) {
            uint32_t player;

            if (CALL(Card_TargetsPlayer, cause->id) == 0)
                return 0;

            kind = (uint16_t)CALL(Card_Kind, cause->id);
            if ((uint32_t)kind - KIND_THE_INEXPERIENCED_SPY > 0x3f)
                return 1;

            switch (kind) {
            case KIND_THE_INEXPERIENCED_SPY:
            case KIND_CONFISCATION:
            case KIND_DELINQUENT_DUO:
            case KIND_THE_FORCEFUL_SENTRY:
                player = effect->player;
                return PLAYER_OF(player)->hand_count != 0;
            case KIND_THE_CHEERFUL_COFFIN:
                player = effect->player ^ 1;
                return PLAYER_OF(player)->hand_count != 0;
            default:
                return 1;
            }
        }

        if (kind == KIND_MAGIC_DRAIN) {
            if ((effect->player ^ cause->player) == 0)
                return 0;
            return (uint16_t)CALL(Card_Type, cause->id) == TYPE_SPELL;
        }

        return 0;
    }

    if (kind == KIND_GRYPHON_WING) {
        if ((effect->player ^ cause->player) == 0)
            return 0;
        return (uint16_t)CALL(Card_Kind, cause->id) == KIND_HARPIES_FEATHER_DUSTER;
    }

    which = (uint32_t)kind - KIND_WHITE_HOLE;
    if (which > KIND_SEVEN_TOOLS_OF_THE_BANDIT - KIND_WHITE_HOLE)
        return 0;

    switch (which) {
    case KIND_WHITE_HOLE - KIND_WHITE_HOLE:
        if ((effect->player ^ cause->player) == 0)
            return 0;
        return (uint16_t)CALL(Card_Kind, cause->id) == KIND_DARK_HOLE;
    case KIND_CALL_OF_THE_GRAVE - KIND_WHITE_HOLE:
        if ((effect->player ^ cause->player) == 0)
            return 0;
        return (uint16_t)CALL(Card_Kind, cause->id) == KIND_MONSTER_REBORN;
    case KIND_ANTI_RAIGEKI - KIND_WHITE_HOLE:
        if ((effect->player ^ cause->player) == 0)
            return 0;
        return (uint16_t)CALL(Card_Kind, cause->id) == KIND_RAIGEKI;
    case KIND_MAGIC_JAMMER - KIND_WHITE_HOLE:
        if ((uint16_t)CALL(Card_Type, cause->id) != TYPE_SPELL)
            return 0;
        return CALL(Hand_HasEnough, (uint32_t)effect->player, 1, 0, 0, 0) != 0;
    case KIND_SEVEN_TOOLS_OF_THE_BANDIT - KIND_WHITE_HOLE:
        if ((uint16_t)CALL(Card_Type, cause->id) != TYPE_TRAP)
            return 0;
        return PLAYER_OF(effect->player)->life > 1000;
    default:
        return 0;
    }
}
