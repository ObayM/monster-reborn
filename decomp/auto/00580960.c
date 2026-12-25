#include "../types/duel.h"

/* whether the card behind effect can answer the card behind cause */
GAME_FN(0x580960, CDECLCALL, uint32_t, CanUse_AgainstEffect, (Effect *effect, Effect *cause, uint32_t mode))
{
    uint16_t cause_flags;
    uint16_t kind;
    uint32_t idx;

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
            uint16_t effect_flags = FIELD(uint16_t, effect, 2);
            uint32_t effect_user = ((uint32_t)(effect_flags >> 14) & 1) ^ ((uint32_t)effect_flags & 1);
            uint16_t cause_flags;
            uint32_t cause_user;

            if ((uint32_t)(Duel_Phase & 1) != 1 - effect_user)
                return 0;

            cause_flags = FIELD(uint16_t, cause, 2);
            cause_user = ((uint32_t)(cause_flags >> 14) & 1) ^ ((uint32_t)cause_flags & 1);
            if (cause_user == effect_user)
                return 0;

            if ((uint16_t)CALL(Card_Type, cause->id) != TYPE_SPELL)
                return 0;

            effect_flags = FIELD(uint16_t, effect, 2);
            return CALL(Place_CanTribute,
                        ((uint32_t)(effect_flags >> 14) & 1) ^ ((uint32_t)effect_flags & 1),
                        (uint32_t)(effect_flags & 1),
                        (uint32_t)((effect_flags >> 1) & 0x1f));
        }

        if (kind == KIND_MYSTICAL_REFPANEL) {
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
                idx = FIELD(uint8_t, effect, 2) & 1;
                return FIELD(uint8_t, (uint8_t *)ADDR(Player_HandCount), idx * 0xd44) != 0;
            case KIND_THE_CHEERFUL_COFFIN:
                idx = (FIELD(uint8_t, effect, 2) & 1) ^ 1;
                return FIELD(uint8_t, (uint8_t *)ADDR(Player_HandCount), idx * 0xd44) != 0;
            default:
                return 1;
            }
        }

        if (kind == KIND_MAGIC_DRAIN) {
            if (((FIELD(uint8_t, effect, 2) ^ FIELD(uint8_t, cause, 2)) & 1) == 0)
                return 0;
            return (uint16_t)CALL(Card_Type, cause->id) == TYPE_SPELL;
        }

        return 0;
    }

    if (kind == KIND_GRYPHON_WING) {
        if (((FIELD(uint8_t, effect, 2) ^ FIELD(uint8_t, cause, 2)) & 1) == 0)
            return 0;
        return (uint16_t)CALL(Card_Kind, cause->id) == KIND_HARPIES_FEATHER_DUSTER;
    }

    idx = (uint32_t)kind - KIND_WHITE_HOLE;
    if (idx > 0xb)
        return 0;

    switch (idx) {
    case 0:     /* White Hole */
        if (((FIELD(uint8_t, effect, 2) ^ FIELD(uint8_t, cause, 2)) & 1) == 0)
            return 0;
        return (uint16_t)CALL(Card_Kind, cause->id) == KIND_DARK_HOLE;
    case 2:     /* answers Monster Reborn */
        if (((FIELD(uint8_t, effect, 2) ^ FIELD(uint8_t, cause, 2)) & 1) == 0)
            return 0;
        return (uint16_t)CALL(Card_Kind, cause->id) == KIND_MONSTER_REBORN;
    case 3:     /* answers Raigeki */
        if (((FIELD(uint8_t, effect, 2) ^ FIELD(uint8_t, cause, 2)) & 1) == 0)
            return 0;
        return (uint16_t)CALL(Card_Kind, cause->id) == KIND_RAIGEKI;
    case 0xa:
        if ((uint16_t)CALL(Card_Type, cause->id) != TYPE_SPELL)
            return 0;
        return CALL(Hand_HasEnough, (uint32_t)(FIELD(uint8_t, effect, 2) & 1), 1, 0, 0, 0) != 0;
    case 0xb:
        if ((uint16_t)CALL(Card_Type, cause->id) != TYPE_TRAP)
            return 0;
        idx = FIELD(uint8_t, effect, 2) & 1;
        return FIELD(uint16_t, (uint8_t *)ADDR(Player_LifePoints), idx * 0xd44) > 1000;
    default:
        return 0;
    }
}
