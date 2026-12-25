#include "../types/duel.h"

/* World Suppression, Numinous Healer and other traps that wait for one thing */
GAME_FN(0x5818c0, CDECLCALL, uint32_t, CanUse_OnTrigger,
        (Effect *effect, Effect *cause, uint32_t part))
{
    uint8_t value_low;
    uint32_t kind;
    uint16_t from;
    uint32_t trigger;

    value_low = FIELD(uint8_t, effect, 0x10);
    if (part != 0) {
        return 0;
    }

    kind = CALL(Card_Kind, (uint32_t)effect->id) & 0xffffu;
    if (kind - KIND_ARMORED_GLASS > 0xa8u) {
        return 0;
    }

    switch (kind) {
    case KIND_ARMORED_GLASS:
        return (effect->from & 0xfc0u) == 0x680u;

    case KIND_WORLD_SUPPRESSION:
        if (cause != NULL &&
            ((uint16_t)CALL(Card_Type, (uint32_t)cause->id)) == TYPE_SPELL &&
            ((uint16_t)CALL(Card_SpellIcon, (uint32_t)cause->id)) == 2u) {
            return 1;
        }
        return 0;

    case KIND_MYSTIC_PROBE:
        if (cause == NULL) {
            return 0;
        }
        if (((uint16_t)CALL(Card_Type, (uint32_t)cause->id)) != TYPE_SPELL) {
            return 0;
        }
        return ((uint16_t)CALL(Card_SpellIcon, (uint32_t)cause->id)) == 4u;

    case KIND_METAL_DETECTOR:
        if (cause == NULL) {
            return 0;
        }
        if (((uint16_t)CALL(Card_Type, (uint32_t)cause->id)) != TYPE_TRAP) {
            return 0;
        }
        return ((uint16_t)CALL(Card_SpellIcon, (uint32_t)cause->id)) == 4u;

    case KIND_NUMINOUS_HEALER:
    case KIND_ATTACK_AND_RECEIVE:
        from = effect->from;
        trigger = ((uint32_t)(from >> 6)) & 0x3fu;
        if (trigger == 0x0eu) {
            if (((effect->value >> 24) & 0x0fu) == (uint32_t)(from & 1u)) {
                return 1;
            }
        } else {
            if (trigger != 0x10u) {
                return 0;
            }
            if (FIELD(uint8_t, effect, 0x12) == (uint8_t)(from & 1u)) {
                return 1;
            }
        }
        return 0;

    case KIND_APPROPRIATE:
        from = effect->from;
        if ((uint32_t)value_low != (uint32_t)(from & 1u) && (Duel_Phase & 0x0eu) != 0) {
            return (from & 0xfc0u) == 0x6c0u;
        }
        return 0;

    case KIND_FORCED_REQUISITION:
        from = effect->from;
        if ((uint32_t)value_low == (uint32_t)(from & 1u)) {
            return (from & 0xfc0u) == 0x780u;
        }
        return 0;
    }

    return 0;
}
