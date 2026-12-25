#include "../cards.h"

/* whether the card's effect picks a monster on the table as its target */
GAME_FN(0x567c90, CDECLCALL, uint32_t, Effect_TargetsMonster, (uint8_t *card))
{
    if (CALL(Card_StaysOnMonster, EFFECT_ID(card)))
        return KIND(EFFECT_ID(card)) != KIND_KUNAI_WITH_CHAIN || FIELD(uint16_t, card, 10) != 2;
    switch (KIND(EFFECT_ID(card))) {
    case KIND_STOP_DEFENSE:
    case KIND_SPELLBINDING_CIRCLE:
    case KIND_HOUSE_OF_ADHESIVE_TAPE:
    case KIND_EATGABOON:
    case KIND_ACID_TRAP_HOLE:
    case KIND_RING_OF_DESTRUCTION:
    case KIND_NEGATE_ATTACK:
    case KIND_CHAIN_DESTRUCTION:
    case KIND_MAGIC_ARM_SHIELD:
    case KIND_TRAP_HOLE:
    case KIND_REINFORCEMENTS:
    case KIND_CASTLE_WALLS:
    case KIND_TRIBUTE_TO_THE_DOOMED:
    case KIND_CHANGE_OF_HEART:
    case KIND_ENEMY_CONTROLLER:
    case KIND_DARKNESS_APPROACHES:
    case KIND_FAIRYS_HAND_MIRROR:
    case KIND_RUSH_RECKLESSLY:
    case KIND_THE_RELIABLE_GUARDIAN:
    case KIND_SNAKE_FANG:
    case KIND_ENCHANTED_JAVELIN:
    case KIND_NOBLEMAN_OF_CROSSOUT:
    case KIND_SEBEKS_BLESSING:
    case KIND_THOUSAND_KNIVES:
    case KIND_MAGIC_CYLINDER:
    case KIND_SOUL_EXCHANGE:
    case KIND_SHADOW_SPELL:
    case KIND_MAKIU:
    case KIND_MICHIZURE:
    case KIND_MONSTER_RECOVERY:
    case KIND_SHIFT:
    case KIND_INTERDIMENSIONAL_MATTER_TRANSPORTER:
    case KIND_SHADOW_OF_EYES:
    case KIND_MASK_OF_WEAKNESS:
    case KIND_JAM_DEFENDER:
    case KIND_OFFERINGS_TO_THE_DOOMED:
    case KIND_COLLECTED_POWER:
    case KIND_DEAL_OF_PHANTOM:
    case KIND_DE_FUSION:
        return 1;
    }
    return 0;
}
