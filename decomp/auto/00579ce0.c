#include "../types/duel.h"

/* whether the equip card the effect comes from may be put on the monster at target */
GAME_FN(0x579ce0, CDECLCALL, uint32_t, Equip_FitsMonster, (Effect *effect, uint32_t target)) {
    uint32_t player = target & 0xff;
    uint32_t place = (target >> 8) & 0xff;
    uint32_t base = (target & 1) * 0xd44 + place * 0x90;

    uint16_t effect_id = effect->id;
    uint16_t effect_from = effect->from;

    uint32_t monster_card = *(uint16_t *)(ADDR(Place_Card) + base) & 0xfff;

    /* the race is asked as if the card the effect points at weren't on the table */
    uint32_t race_ignore_stamp;
    if ((effect_from & 0x3e) <= 0x14) {
        uint32_t from_off = ((effect_from >> 1) & 0x1f) * 0x90 + (effect_from & 1) * 0xd44;
        race_ignore_stamp = *(uint16_t *)(ADDR(Place_Card) + 4 + from_off);
    } else {
        race_ignore_stamp = 0;
    }

    uint16_t race = (uint16_t)CALL(Monster_RaceWithout, player, place, race_ignore_stamp);
    uint16_t attribute = (uint16_t)CALL(Monster_Attribute, player, place);

    if (place >= 5) return 0;
    if ((*(uint32_t *)(ADDR(Place_Card) + base) & 0xfff) == 0) return 0;
    if ((*(uint8_t *)(ADDR(Place_Flags) + base) & 2) == 0) return 0;

    uint32_t id = CALL(Card_Kind, (uint32_t)effect_id | ((uint32_t)ORIG_STACK(uint16_t, 0x16) << 16)) & 0xffff;

    switch (id) {
    case KIND_COCOON_OF_EVOLUTION:
        if ((uint16_t)CALL(Card_Kind, monster_card) != KIND_PETIT_MOTH) return 0;
        if ((effect->player & 1) != player) return 0;
        return CALL(Place_CountLinkedKind, player, place, KIND_COCOON_OF_EVOLUTION) == 0;
    case KIND_LEGENDARY_SWORD:
    case 0x49e:
    case 0x58e:
    case 0x60e:
        return race == 0x0f;
    case KIND_SWORD_OF_DARK_DESTRUCTION:
        return attribute == 2;
    case KIND_DARK_ENERGY:
        return race == 3;
    case KIND_AXE_OF_DESPAIR:
    case KIND_BLACK_PENDANT:
    case KIND_HORN_OF_LIGHT:
    case KIND_HORN_OF_THE_UNICORN:
    case KIND_MALEVOLENT_NUZZLER:
    case KIND_MEGAMORPH:
    case KIND_METALMORPH:
    case KIND_SWORD_OF_DEEP_SEATED:
    case KIND_STIM_PACK:
    case 0x4da:
    case 0x4e9:
    case 0x4ea:
    case 0x521:
    case 0x58b:
    case 0x58c:
    case 0x5a8:
    case 0x5a9:
    case 0x5aa:
    case 0x60c:
        return 1;
    case KIND_LASER_CANNON_ARMOR:
    case KIND_INSECT_ARMOR_WITH_LASER_CANNON:
        return race == 0x0a;
    case KIND_ELFS_LIGHT:
    case KIND_BRIGHT_CASTLE:
        return attribute == 1;
    case KIND_BEAST_FANGS:
        return race == 0x0b;
    case KIND_STEEL_SHELL:
        return attribute == 3;
    case KIND_VILE_GERMS:
        return race == 0x0d;
    case KIND_SILVER_BOW_AND_ARROW:
        return race == 0x11;
    case KIND_DRAGON_TREASURE:
        return race == 1;
    case KIND_ELECTRO_WHIP:
        return race == 0x13;
    case KIND_CYBER_SHIELD: {
        uint32_t monster = CALL(Card_Kind, monster_card) & 0xffff;
        if (monster >= KIND_HARPIE_LADY && monster <= KIND_HARPIE_LADY_SISTERS) return 1;
        return monster == 0x4e1;
    }
    case KIND_MYSTICAL_MOON:
        return race == 0x0c;
    case KIND_VIOLET_CRYSTAL:
        return race == 2;
    case KIND_BOOK_OF_SECRET_ARTS:
        return race == 0x12;
    case KIND_INVIGORATION:
        return attribute == 5;
    case KIND_MACHINE_CONVERSION_FACTORY:
    case KIND_7_COMPLETED:
        return race == 7;
    case KIND_RAISE_BODY_HEAT:
        return race == 9;
    case KIND_FOLLOW_WIND:
        return race == 0x10;
    case KIND_POWER_OF_KAISHIN:
        return race == 0x0e;
    case KIND_KUNAI_WITH_CHAIN:
    case KIND_RING_OF_MAGNETISM:
        return (effect->player & 1) == player;
    case KIND_LEVEL_UP:
        return (uint16_t)CALL(Card_Kind, monster_card) == KIND_SILENT_MAGICIAN_LV4;
    case KIND_SALAMANDRA:
    case KIND_BURNING_SPEAR:
        return attribute == 4;
    case KIND_GUST_FAN:
        return attribute == 6;
    case KIND_GERM_INFECTION:
    case KIND_PARALYZING_POTION:
        return race != 7;
    case 0x42c:
    case 0x5ea:
        return (effect->player & 1) != player;
    case 0x604:
        return (uint16_t)CALL(Card_Kind, monster_card) == 0x53b;
    default:
        return 0;
    }
}
