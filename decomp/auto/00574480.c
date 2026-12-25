#include "../types/duel.h"

/* the equip cards that don't fit every monster */
static int Equip_NeedsFitCheck(uint32_t kind) {
    switch (kind) {
    case KIND_BRIGHT_CASTLE: case KIND_MYSTICAL_MOON:
    case KIND_LEGENDARY_SWORD: case KIND_SWORD_OF_DARK_DESTRUCTION: case KIND_DARK_ENERGY:
    case KIND_LASER_CANNON_ARMOR: case KIND_INSECT_ARMOR_WITH_LASER_CANNON: case KIND_ELFS_LIGHT:
    case KIND_BEAST_FANGS: case KIND_STEEL_SHELL: case KIND_VILE_GERMS:
    case KIND_SILVER_BOW_AND_ARROW: case KIND_DRAGON_TREASURE: case KIND_ELECTRO_WHIP: case KIND_CYBER_SHIELD:
    case KIND_LEVEL_UP: case KIND_SALAMANDRA:
    case KIND_VIOLET_CRYSTAL: case KIND_BOOK_OF_SECRET_ARTS: case KIND_INVIGORATION:
    case KIND_MACHINE_CONVERSION_FACTORY: case KIND_RAISE_BODY_HEAT: case KIND_FOLLOW_WIND: case KIND_POWER_OF_KAISHIN:
    case KIND_SWORD_OF_DRAGONS_SOUL:
    case KIND_7_COMPLETED: case KIND_BURNING_SPEAR: case KIND_GUST_FAN:
    case KIND_GERM_INFECTION: case KIND_PARALYZING_POTION: case KIND_RING_OF_MAGNETISM:
    case KIND_LIGHTNING_BLADE: case KIND_CYCLON_LASER: case KIND_DRAGONIC_ATTACK:
        return 1;
    }
    return 0;
}

/* A face down monster loses everything attached. Otherwise destroys the equips that don't fit any more */
GAME_FN(0x574480, CDECLCALL, uint32_t, Monster_SettleEquips, (uint32_t player, uint32_t place)) {
    uint32_t owner = player & 1;
    uint32_t offset = place * 0x90 + owner * 0xd44;
    int32_t i;
    if ((GAME_VAR(uint8_t, ADDR(Place_Flags) + offset) & 2) == 0) {
        return CALL(Monster_DestroyAttached, player, place, 0);
    }
    for (i = 0; GAME_VAR(uint16_t, ADDR(Place_LinkCount) + offset) != 0; ) {
        uint16_t link_from = GAME_VAR(uint16_t, ADDR(Place_LinkFrom) + offset + i * 2);
        uint32_t equip_player = link_from & 0xff;
        uint32_t equip_place = (link_from >> 8) & 0xff;
        uint8_t link_kind = GAME_VAR(uint8_t, ADDR(Place_LinkKind) + offset + i * 2);
        uint32_t kind = CALL(Card_Kind, GAME_VAR(uint16_t, ADDR(Place_Card) + offset) & 0xfff) & 0xffff;
        int check_fit = 1;
        if (kind == KIND_GEARFRIED_THE_IRON_KNIGHT) {
            uint32_t word = GAME_VAR(uint32_t, ADDR(Place_Card) + offset);
            uint32_t prohibited = CALL(Card_IsProhibited, word & 0xfff, ((word >> 12) & 1) + ((word >> 24) & 0x7f) * 2);
            if (prohibited == 0) {
                uint8_t type = link_kind & 0xf;
                check_fit = 0;
                if (type == LINK_EQUIP || (type >= LINK_EQUIP_MARK && type <= LINK_ABSORBED)) {
                    uint32_t word2 = GAME_VAR(uint32_t, ADDR(Place_Card) + offset);
                    CALL(Place_Destroy, equip_player, equip_place, (uint32_t)(equip_player != player), word2 & 0xfff);
                }
            }
        }
        if (check_fit) {
            if ((link_kind & 0xf) == LINK_EQUIP) {
                uint32_t equip_offset = equip_place * 0x90 + (equip_player & 1) * 0xd44;
                uint32_t word = GAME_VAR(uint32_t, ADDR(Place_Card) + equip_offset);
                uint16_t equip_id = (uint16_t)(word & 0xfff);
                uint32_t equip_kind = CALL(Card_Kind, (uint32_t)equip_id) & 0xffff;
                if (Equip_NeedsFitCheck(equip_kind)) {
                    /* the equip card as an effect, the way Equip_FitsMonster takes it */
                    Effect effect;
                    effect.id = equip_id;
                    effect.from = (uint16_t)(((equip_place & 0x1f) << 1) | (equip_player & 1));
                    effect.flags = (uint16_t)((Card_Serial(word) << 5) & 0x1fe0);
                    for (int k = 0; k < 5; k++)
                        effect.targets[k] = 0;
                    effect.value = 0;
                    if (!CALL(Equip_FitsMonster, &effect, TABLE_SPOT(player & 0xff, place & 0xff))) {
                        CALL(Place_Destroy, equip_player, equip_place, 0, (uint32_t)equip_id);
                    }
                }
            }
        }
        i++;
        if (!(i < (int32_t)GAME_VAR(uint16_t, ADDR(Place_LinkCount) + offset))) break;
    }
    return 0;
}
