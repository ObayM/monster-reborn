#include "../types/duel.h"

/* The attack and defense bonus the equip card gives the monster it's on, if that monster matches */
GAME_FN(0x56fd40, CDECLCALL, uint32_t, Equip_AddBonus,
        (uint8_t *monster, uint32_t equipIndex, uint32_t *outAttack, uint32_t *outDefense))
{
    uint32_t attackBonus = 0;
    uint32_t defenseBonus = 0;
    uint32_t kind = CALL(Card_Kind, equipIndex) & 0xffff;

    switch (kind) {
    case KIND_LEGENDARY_SWORD:
        if (monster[2] == KIND_TIME_WIZARD) { attackBonus = 300; defenseBonus = 300; }
        break;
    case KIND_SWORD_OF_DARK_DESTRUCTION:
        if (monster[3] == 2) { attackBonus = 400; defenseBonus = (uint32_t)-200; }
        break;
    case KIND_DARK_ENERGY:
        if (monster[2] == KIND_BABY_DRAGON) { attackBonus = 300; defenseBonus = 300; }
        break;
    case KIND_AXE_OF_DESPAIR:
        attackBonus = 1000;
        break;
    case KIND_LASER_CANNON_ARMOR:
        if (monster[2] == KIND_SWORD_ARM_OF_DRAGON) { attackBonus = 300; defenseBonus = 300; }
        break;
    case KIND_INSECT_ARMOR_WITH_LASER_CANNON:
        if (monster[2] == KIND_SWORD_ARM_OF_DRAGON) attackBonus = 700;
        break;
    case KIND_ELFS_LIGHT:
        if (monster[3] == 1) { attackBonus = 400; defenseBonus = (uint32_t)-200; }
        break;
    case KIND_BEAST_FANGS:
        if (monster[2] == KIND_AMAZONESS_PALADIN) { attackBonus = 300; defenseBonus = 300; }
        break;
    case KIND_STEEL_SHELL:
        if (monster[3] == 3) { attackBonus = 400; defenseBonus = (uint32_t)-200; }
        break;
    case KIND_VILE_GERMS:
        if (monster[2] == KIND_CYBER_DINOSAUR) { attackBonus = 300; defenseBonus = 300; }
        break;
    case KIND_BLACK_PENDANT:
        attackBonus = 500;
        break;
    case KIND_SILVER_BOW_AND_ARROW:
        if (monster[2] == KIND_LEFT_LEG_OF_THE_FORBIDDEN_ONE) { attackBonus = 300; defenseBonus = 300; }
        break;
    case KIND_HORN_OF_LIGHT:
        defenseBonus = 800;
        break;
    case KIND_HORN_OF_THE_UNICORN:
        attackBonus = 700;
        defenseBonus = 700;
        break;
    case KIND_DRAGON_TREASURE:
        if (monster[2] == KIND_MYSTICAL_ELF) { attackBonus = 300; defenseBonus = 300; }
        break;
    case KIND_ELECTRO_WHIP:
        if (monster[2] == KIND_LEFT_ARM_OF_THE_FORBIDDEN_ONE) { attackBonus = 300; defenseBonus = 300; }
        break;
    case KIND_CYBER_SHIELD:
        if ((CALL(Card_Kind, *(uint16_t *)monster) & 0xffff) == KIND_HARPIE_LADY) attackBonus = 500;
        else if ((CALL(Card_Kind, *(uint16_t *)monster) & 0xffff) == KIND_HARPIE_LADY_SISTERS) attackBonus = 500;
        else if ((CALL(Card_Kind, *(uint16_t *)monster) & 0xffff) == KIND_CYBER_HARPIE_LADY) attackBonus = 500;
        break;
    case KIND_MYSTICAL_MOON:
        if (monster[2] == KIND_TYHONE) { attackBonus = 300; defenseBonus = 300; }
        break;
    case KIND_MALEVOLENT_NUZZLER:
        attackBonus = 700;
        break;
    case KIND_VIOLET_CRYSTAL:
        if (monster[2] == KIND_HITOTSU_ME_GIANT) { attackBonus = 300; defenseBonus = 300; }
        break;
    case KIND_BOOK_OF_SECRET_ARTS:
        if (monster[2] == KIND_RIGHT_ARM_OF_THE_FORBIDDEN_ONE) { attackBonus = 300; defenseBonus = 300; }
        break;
    case KIND_INVIGORATION:
        if (monster[3] == 5) { attackBonus = 400; defenseBonus = (uint32_t)-200; }
        break;
    case KIND_MACHINE_CONVERSION_FACTORY:
        if (monster[2] == KIND_NANOBREAKER) { attackBonus = 300; defenseBonus = 300; }
        break;
    case KIND_RAISE_BODY_HEAT:
        if (monster[2] == KIND_BLACKLAND_FIRE_DRAGON) { attackBonus = 300; defenseBonus = 300; }
        break;
    case KIND_FOLLOW_WIND:
        if (monster[2] == KIND_RIGHT_LEG_OF_THE_FORBIDDEN_ONE) { attackBonus = 300; defenseBonus = 300; }
        break;
    case KIND_POWER_OF_KAISHIN:
        if (monster[2] == KIND_FLAME_SWORDSMAN) { attackBonus = 300; defenseBonus = 300; }
        break;

    case KIND_KUNAI_WITH_CHAIN:
        attackBonus = 500;
        break;
    case KIND_SALAMANDRA:
        if (monster[3] == 4) attackBonus = 700;
        break;
    case KIND_METALMORPH:
        attackBonus = 300;
        defenseBonus = 300;
        break;
    case KIND_BRIGHT_CASTLE:
        if (monster[3] == 1) attackBonus = 700;
        break;
    case KIND_BURNING_SPEAR:
        if (monster[3] == 4) { attackBonus = 400; defenseBonus = (uint32_t)-200; }
        break;
    case KIND_GUST_FAN:
        if (monster[3] == 6) { attackBonus = 400; defenseBonus = (uint32_t)-200; }
        break;
    case KIND_SWORD_OF_DEEP_SEATED:
        attackBonus = 500;
        defenseBonus = 500;
        break;
    case KIND_RING_OF_MAGNETISM:
        attackBonus = (uint32_t)-500;
        defenseBonus = (uint32_t)-500;
        break;
    case KIND_SWORD_OF_DRAGONS_SOUL:
        if (monster[2] == KIND_TIME_WIZARD) attackBonus = 700;
        break;
    case KIND_BEAST_OF_GILFER:
        attackBonus = (uint32_t)-500;
        break;
    case KIND_MASK_OF_BRUTALITY:
        attackBonus = 1000;
        defenseBonus = (uint32_t)-1000;
        break;
    case KIND_LIGHTNING_BLADE:
        if (monster[2] == KIND_TIME_WIZARD) attackBonus = 800;
        break;
    case 0x604:
        if ((CALL(Card_Kind, *(uint16_t *)monster) & 0xffff) == KIND_GRADIUS) attackBonus = 300;
        break;
    default:
        break;
    }

    *outAttack = *outAttack + attackBonus;
    *outDefense = *outDefense + defenseBonus;
    return (uint32_t)outDefense;
}
