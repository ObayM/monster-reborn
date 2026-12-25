#include "../types/chain.h"

/* is this card worth stopping for after what just happened? */
GAME_FN(0x5976f0, CDECLCALL, uint32_t, Chain_FitsMoment, (uint32_t player, uint32_t card, uint32_t trigger)) {
    switch (trigger) {
    case TRIGGER_DRAW_PHASE_OVER:
        if (IS_COMPUTER(player))
            return 1;
        if (player == DUEL.phase.player)
            return 0;
        return (uint16_t)CALL(Card_Type, card) == TYPE_TRAP;
    case TRIGGER_END_PHASE:
        if (IS_COMPUTER(player))
            return 1;
        return player != DUEL.phase.player;
    case TRIGGER_NORMAL_SUMMON:
    case TRIGGER_FLIP_SUMMON: {
        uint32_t kind = (uint16_t)CALL(Card_Kind, card);
        if (kind == KIND_CHAIN_DESTRUCTION || kind == KIND_TRAP_HOLE || kind == KIND_TORRENTIAL_TRIBUTE
                || kind == KIND_HOUSE_OF_ADHESIVE_TAPE || kind == KIND_EATGABOON)
            return 1;
        return CALL(Card_IsMonster, card) != 0;
    }
    case TRIGGER_SPECIAL_SUMMON: {
        uint32_t kind = (uint16_t)CALL(Card_Kind, card);
        if (kind == KIND_CHAIN_DESTRUCTION || kind == KIND_SHADOW_OF_EYES || kind == KIND_TORRENTIAL_TRIBUTE)
            return 1;
        return CALL(Card_IsMonster, card) != 0;
    }
    case TRIGGER_SET_OR_TURNED:
        return (uint16_t)CALL(Card_Kind, card) == KIND_SHADOW_OF_EYES;
    case TRIGGER_BATTLE_CALCULATED:
    case TRIGGER_BATTLE_DAMAGE:
    case TRIGGER_TARGET_FLIPPED:
    case 0x14:
    case TRIGGER_DESTROYED_IN_BATTLE:
        return CALL(Card_CheckIdSet, card, trigger);
    case TRIGGER_EFFECT_DAMAGE: {
        uint32_t kind = (uint16_t)CALL(Card_Kind, card);
        return kind == KIND_NUMINOUS_HEALER || kind == KIND_ATTACK_AND_RECEIVE;
    }
    case TRIGGER_ATTACK:
        return 1;
    case TRIGGER_BATTLE_ENDS:
        if (player == DUEL.phase.player)
            return 0;
        return (uint16_t)CALL(Card_Kind, card) == KIND_ULTIMATE_OFFERING;
    case TRIGGER_LINKED:
        return (uint16_t)CALL(Card_Kind, card) == KIND_ARMORED_GLASS;
    case TRIGGER_DRAWN:
        return (uint16_t)CALL(Card_Kind, card) == KIND_APPROPRIATE;
    case TRIGGER_LEFT_TABLE: {
        uint32_t kind = (uint16_t)CALL(Card_Kind, card);
        return kind == KIND_GUST || kind == KIND_DRIVING_SNOW || kind == KIND_MAJOR_RIOT || kind == KIND_MICHIZURE;
    }
    case TRIGGER_DISCARDED:
        return (uint16_t)CALL(Card_Kind, card) == KIND_FORCED_REQUISITION;
    default:
        return 0;
    }
}
