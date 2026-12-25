/* Attack, defense, race and attribute with everything that changes them */
#include "../types/duel.h"

typedef struct MonsterStats MonsterStats;

struct MonsterStats {
    uint16_t id;    /* 0x00 */
    uint16_t flags; /* 0x02  low byte the race, high byte the attribute */
    int32_t atk;    /* 0x04 */
    int32_t def;    /* 0x08 */
};
_Static_assert(offsetof(MonsterStats, id) == 0 && offsetof(MonsterStats, flags) == 2 &&
               offsetof(MonsterStats, atk) == 4 && offsetof(MonsterStats, def) == 8, "MonsterStats");

/* Works out a monster's attack and defense with the effects on the table counted in */
GAME_FN(0x56dd30, CDECLCALL, void, Monster_CalcStats, (uint32_t player, int32_t idx, MonsterStats *out)) {
    int32_t atk_bonus = 0;
    int32_t atk_mark = 0, atk_equip = 0, def_bonus = 0, atk_total = 0, def_mark = 0, def_equip = 0, field_def = 0,
        field_atk = 0;
    uint32_t ignores_spells;
    uint32_t side;
    uint32_t place_offset, place, player_offset;
    uint32_t kind, card_word;
    int32_t prohibited;
    uint32_t flags;

    ignores_spells = CALL(Monster_IgnoresSpells, player, idx);
    side = player & 1;
    out->flags = 0;
    out->atk = 0;
    out->def = 0;
    place_offset = (uint32_t)idx * 0x90 + side * 0xd44;
    place = ADDR(Place_Card) + place_offset;
    player_offset = side * 0xd44;
    out->id = GAME_VAR(uint16_t, place) & 0xfff;
    if (out->id == 0) return;
    if (idx >= 5) return;

    {
        uint8_t race = (uint8_t)CALL(Monster_Race, player, idx);
        out->flags = (uint16_t)(((uint8_t)(race ^ (uint8_t)out->flags)) ^ out->flags);
        uint8_t attribute = (uint8_t)CALL(Monster_Attribute, player, idx);
        out->flags = (uint16_t)(((uint32_t)attribute << 8) | (uint8_t)out->flags);
    }
    out->atk = (int32_t)(CALL(Card_Attack, (uint32_t)out->id) & 0xffff);
    out->def = (int32_t)(CALL(Card_Defense, (uint32_t)out->id) & 0xffff);
    if ((GAME_VAR(uint8_t, place + 6) & 2) == 0) return;

    card_word = GAME_VAR(uint32_t, place);
    prohibited = (int32_t)CALL(Card_IsProhibited, (uint32_t)out->id, ((card_word >> 12) & 1) +
        ((card_word >> 24) & 0x7f) * 2);
    if (prohibited == 0) {
        kind = CALL(Card_Kind, (uint32_t)out->id) & 0xffff;
        switch (kind) {
        case KIND_THE_FANG_OF_CRITIAS:
            if ((GAME_VAR(uint8_t, place + 7) & 2) == 0) {
                int32_t mark = (int32_t)CALL(Place_FindMark, player, idx, KIND_THE_FANG_OF_CRITIAS);
                if (mark >= 0) {
                    uint32_t link_index = (uint32_t)mark + (uint32_t)idx * 0x48 + side * 0x6a2;
                    if (GAME_VAR(uint8_t, ADDR(Place_LinkValue) + link_index * 2) == 1) {
                        out->atk = (int32_t)((CALL(Card_Attack, (uint32_t)out->id) & 0xffff) << 1);
                        out->def = (int32_t)((CALL(Card_Defense, (uint32_t)out->id) & 0xffff) << 1);
                        break;
                    }
                }
                out->atk = (int32_t)CALL(Half_RoundUp, CALL(Card_Attack, (uint32_t)out->id) & 0xffff);
                out->def = (int32_t)CALL(Half_RoundUp, CALL(Card_Defense, (uint32_t)out->id) & 0xffff);
            }
            break;
        case KIND_HARPIES_PET_DRAGON: {
            int32_t cyber = (int32_t)CALL(Field_CountFaceUpBoth, KIND_CYBER_HARPIE_LADY);
            int32_t harpie = (int32_t)CALL(Field_CountFaceUpBoth, KIND_HARPIE_LADY);
            atk_bonus = (cyber + harpie) * 300;
            def_bonus = atk_bonus;
            break;
        }
        case KIND_BOTANICAL_LION: {
            int32_t own = (int32_t)CALL(Field_CountRace, 0, 0xd);
            int32_t theirs = (int32_t)CALL(Field_CountRace, 1, 0xd);
            atk_bonus = own * 100 + theirs * 100;
            break;
        }
        case KIND_AMAZONESS_PALADIN:
            atk_bonus = (int32_t)CALL(Field_CountFaceUp, player, KIND_AMAZONESS_TIGER) * 500;
            break;
        case KIND_PUMPKING_THE_KING_OF_GHOSTS: {
            uint32_t flag_word = GAME_VAR(uint16_t, place + 6);
            uint32_t turn_bits = flag_word & 0x3c;
            uint32_t turns = (turn_bits <= 0x10) ? ((flag_word >> 2) & 0xf) : 4;
            uint32_t not_ready = (~flag_word >> 9) & 1;
            atk_bonus = (int32_t)((turns + not_ready) * 100);
            def_bonus = (int32_t)((not_ready + turns) * 100);
            break;
        }
        case KIND_RED_EYES_DARKNESS_DRAGON:
            if ((uint16_t)GAME_VAR(uint8_t, ADDR(Player_GraveCount) + player_offset) != 0) {
                uint32_t grave_card = ADDR(Player_Grave) + player_offset;
                int32_t i = 0;
                do {
                    uint32_t type = CALL(Card_Type, GAME_VAR(uint16_t, grave_card) & 0xfff);
                    if ((uint16_t)type < TYPE_TRAP) atk_bonus += 100;
                    i++;
                    grave_card += 4;
                } while (i < (int32_t)GAME_VAR(uint8_t, ADDR(Player_GraveCount) + player_offset));
            }
            break;
        case KIND_MACHINE_KING: {
            int32_t own = (int32_t)CALL(Field_CountRace, 0, 7);
            int32_t theirs = (int32_t)CALL(Field_CountRace, 1, 7);
            atk_bonus = own * 100 + theirs * 100;
            break;
        }
        case KIND_MAHA_VAILO:
            atk_bonus = (int32_t)CALL(Monster_CountEquips, player, idx) * 500;
            break;
        case KIND_MUKA_MUKA:
            atk_bonus = (int32_t)GAME_VAR(uint8_t, ADDR(Player_HandCount) + player_offset) * 300;
            def_bonus = atk_bonus;
            break;
        case KIND_AMAZONESS_TIGER:
            atk_bonus = (int32_t)CALL(Field_CountFaceUp, player, KIND_AMAZONESS_PALADIN) * 500;
            break;
        case KIND_INSECT_QUEEN: {
            int32_t own = (int32_t)CALL(Field_CountRace, 0, 10);
            int32_t theirs = (int32_t)CALL(Field_CountRace, 1, 10);
            atk_bonus = own * 200 + theirs * 200;
            break;
        }
        case KIND_DARK_MAGICIAN_GIRL: {
            int32_t side;
            for (side = 0; side < 2; side++) {
                uint32_t grave_offset = ((uint32_t)side & 1) * 0xd44;
                if ((uint16_t)GAME_VAR(uint8_t, ADDR(Player_GraveCount) + grave_offset) != 0) {
                    uint32_t grave_card = ADDR(Player_Grave) + grave_offset;
                    int32_t i = 0;
                    do {
                        uint32_t grave_kind = CALL(Card_Kind, GAME_VAR(uint16_t, grave_card) & 0xfff) & 0xffff;
                        if (grave_kind == KIND_SKILLED_DARK_MAGICIAN || grave_kind == KIND_DARK_MAGICIAN ||
                            grave_kind == KIND_MAGICIAN_OF_BLACK_CHAOS ||
                                grave_kind == KIND_DARK_ERADICATOR_WARLOCK) atk_bonus += 300;
                        i++;
                        grave_card += 4;
                    } while (i < (int32_t)GAME_VAR(uint8_t, ADDR(Player_GraveCount) + grave_offset));
                }
            }
            break;
        }
        case KIND_BUSTER_BLADER: {
            uint32_t other = (0xffffffffu - player) & 1;
            uint32_t grave_offset = other * 0xd44;
            int32_t count;
            if ((uint16_t)GAME_VAR(uint8_t, ADDR(Player_GraveCount) + grave_offset) != 0) {
                uint32_t grave_card = ADDR(Player_Grave) + grave_offset;
                int32_t i = 0;
                do {
                    uint32_t type = CALL(Card_Type, GAME_VAR(uint16_t, grave_card) & 0xfff);
                    if ((uint16_t)type == 1) atk_bonus += 500;
                    i++;
                    grave_card += 4;
                } while (i < (int32_t)GAME_VAR(uint8_t, ADDR(Player_GraveCount) + grave_offset));
            }
            count = (int32_t)CALL(Field_CountRace, 1 - player, 1);
            atk_bonus += count * 500;
            break;
        }
        case KIND_INFERNAL_INCINERATOR:
            atk_bonus = (int32_t)GAME_VAR(uint8_t, ADDR(Player_HandCount) + player_offset) * -400;
            def_bonus = atk_bonus;
            break;
        case KIND_BERSERK_DRAGON: {
            int32_t count = (int32_t)CALL(Field_CountMonsters, 1 - player);
            if (count > 0) atk_bonus = -1000;
            break;
        }
        case KIND_SLATE_WARRIOR: {
            int32_t count = (int32_t)CALL(Field_CountFaceUpBoth, KIND_HARPIE_LADY_2);
            if (count == 0 && (GAME_VAR(uint8_t, place + 7) & 2) == 0) {
                atk_bonus = 500;
                def_bonus = 500;
            }
            break;
        }
        case KIND_RARE_METAL_DRAGON: {
            int32_t count = (int32_t)CALL(Field_CountMonsters, 1 - player);
            atk_bonus = count * -200;
            break;
        }
        case KIND_BLASTER_DRAGON_RULER_OF_INFERNOS: {
            uint8_t phase = Duel_Phase;
            if (player != (uint32_t)(phase & 1)) break;
            if ((phase & 0xe) == 6) atk_bonus = 300;
            break;
        }
        case KIND_REDOX_DRAGON_RULER_OF_BOULDERS: {
            uint8_t phase = Duel_Phase;
            if (player == (uint32_t)(phase & 1)) break;
            if ((phase & 0xe) == 6) atk_bonus = 300;
            break;
        }
        default:
            break;
        }
    }

    flags = out->flags;
    if ((flags & 0xff) != 0 && (flags & 0xff) < TYPE_TRAP && (uint8_t)flags == 0xd) {
        atk_bonus += (int32_t)CALL(Field_CountInPosition, player, KIND_FAIRY_KING_TRUESDALE, 1) * 500;
        def_bonus += (int32_t)CALL(Field_CountInPosition, player, KIND_FAIRY_KING_TRUESDALE, 1) * 500;
    }

    flags = out->flags;
    if ((flags & 0xff00) != 0 && (flags & 0xff00) < 0x700 && ignores_spells == 0) {
        int32_t attr_offset = 0;
        uint32_t table_at = ADDR(Monster_FieldAttributeBoosts2);
        do {
            int32_t count = (int32_t)CALL(Field_CountActiveBoth, (uint32_t)(int32_t)GAME_VAR(int16_t, table_at));
            table_at += 0x10;
            uint32_t table_index = ((uint32_t)out->flags >> 8) + (uint32_t)attr_offset;
            attr_offset += 8;
            atk_bonus += (int32_t)GAME_VAR(int16_t, ADDR(Monster_FieldAttributeBoosts2) + table_index * 2) * count;
        } while ((int32_t)table_at < ADDR(Duel_KeyCardKinds));
        if ((out->flags & 0xff00) == 0x300) {
            int32_t count = (int32_t)CALL(Field_CountActiveBoth, KIND_LIGHTNING_BLADE);
            atk_bonus += count * -500;
        }
    }

    {
        uint8_t phase = Duel_Phase;
        if (player == (uint32_t)(phase & 1) && (phase & 0xe) == 6) {
            int32_t count = (int32_t)CALL(Field_CountActive, 1 - player,
                KIND_BLACK_LUSTER_SOLDIER_ENVOY_OF_THE_BEGINNING);
            atk_bonus += count * -300;
        }
    }

    {
        int32_t e = (int32_t)CALL(Monster_CountAquaChorus, player, idx) * 500;
        atk_bonus += e;
        def_bonus += e;
    }
    atk_total = atk_bonus;

    if ((Duel_Flags & 0x20000) == 0 && ignores_spells == 0) {
        int32_t def_add = 0;
        int32_t k;
        field_def = 0;
        field_atk = 0;
        for (k = 0; k < 2; k++) {
            uint32_t grave_offset = ((uint32_t)k & 1) * 0xd44;
            uint32_t field_id = GAME_VAR(uint16_t, ADDR(FieldPlace_Card) + grave_offset) & 0xfff;
            if (field_id != 0 && (GAME_VAR(uint8_t, ADDR(FieldPlace_State) + grave_offset) & 0x20) == 0 &&
                (GAME_VAR(uint8_t, ADDR(FieldPlace_Flags) + grave_offset) & 2) != 0) {
                uint32_t field_kind = CALL(Card_Kind, field_id);
                uint32_t terrain = CALL(Terrain_FromKind, field_kind);
                if ((uint16_t)(Duel_Terrain & 0xf) == (uint16_t)terrain) {
                    uint32_t field_kind = CALL(Card_Kind, field_id) & 0xffff;
                    uint32_t flags2 = out->flags;
                    if (field_kind > KIND_CHORUS_OF_SANCTUARY) {
                        if (field_kind >= KIND_GAIA_POWER && field_kind <= KIND_THE_SEAL_OF_ORICHALCOS &&
                            (flags2 & 0xff00) != 0 &&
                            (flags2 & 0xff00) < 0x700) {
                            uint32_t atk_row = CALL(Card_Kind, field_id) & 0xffff;
                            int32_t atk_index = (int32_t)(((uint32_t)out->flags >> 8) + atk_row * 8) - 0x2328;
                            field_atk = (int32_t)GAME_VAR(int16_t, ADDR(Monster_FieldAttributeBoosts) +
                                (uint32_t)atk_index * 2) * 500;
                            uint32_t def_row = CALL(Card_Kind, field_id) & 0xffff;
                            int32_t def_index = (int32_t)(((uint32_t)out->flags >> 8) + def_row * 8) - 0x2328;
                            def_add = (int32_t)GAME_VAR(int16_t, ADDR(Monster_FieldAttributeBoosts) +
                                (uint32_t)def_index *
                                2) * -400;
                            field_def = def_add;
                        }
                    } else if (field_kind == KIND_CHORUS_OF_SANCTUARY) {
                        if ((GAME_VAR(uint8_t, place + 6) & 1) != 0) {
                            def_add = 500;
                            field_def = def_add;
                        }
                    } else if (field_kind >= KIND_FOREST && field_kind <= KIND_YAMI && (flags2 & 0xff) != 0 &&
                        (flags2 & 0xff) < 0x15) {
                        uint32_t atk_row = CALL(Card_Kind, field_id) & 0xffff;
                        field_atk = (int32_t)GAME_VAR(int16_t, ADDR(Monster_FieldRaceBoosts) +
                            (((uint32_t)(out->flags & 0xff)) + (atk_row - 0x149) * 24) * 2);
                        uint32_t def_row = CALL(Card_Kind, field_id) & 0xffff;
                        def_add = (int32_t)GAME_VAR(int16_t, ADDR(Monster_FieldRaceBoosts) +
                            (((uint32_t)(out->flags & 0xff)) +
                            (def_row - 0x149) * 24) * 2);
                        field_def = def_add;
                    }
                    {
                        int32_t link = (int32_t)CALL(Place_FindLink, player, idx, k, 10);
                        if (link == -1) {
                            def_bonus += def_add;
                            atk_total += field_atk;
                            field_def = 0;
                            field_atk = 0;
                        }
                    }
                    break;
                }
            }
        }
    }

    if (GAME_VAR(uint16_t, place + 0xa) != 0) {
        uint32_t link_base = (uint32_t)idx * 0x48 + side * 0x6a2;
        int32_t i = 0;
        do {
            uint32_t offset = ((uint32_t)i + link_base) * 2;
            uint8_t link_byte = GAME_VAR(uint8_t, ADDR(Place_LinkKind) + offset);
            uint32_t link_from = GAME_VAR(uint16_t, ADDR(Place_LinkFrom) + offset);
            uint32_t link_value = GAME_VAR(uint8_t, ADDR(Place_LinkValue) + offset);
            uint32_t type = link_byte & 0xf;
            uint32_t from_place = (link_from >> 8) & 0xff;
            uint32_t from_player = link_from & 0xff;

            switch (type) {
            case LINK_EQUIP: {
                uint32_t equip_side = from_player & 1;
                uint32_t equip_offset = equip_side * 0xd44;
                uint32_t target = ADDR(Place_Card) + from_place * 0x90 + equip_offset;
                if ((GAME_VAR(uint32_t, target) & 0xfff) != 0 && (GAME_VAR(uint8_t, target + 6) & 2) != 0 &&
                    (GAME_VAR(uint8_t, target + 0x8c) & 0x20) == 0 &&
                    (Duel_Flags & 0x10000) == 0 && (Duel_Flags & 0x10) == 0 &&
                    (ignores_spells == 0 || (uint16_t)CALL(Card_Type, GAME_VAR(uint16_t,
                        target) & 0xfff) == TYPE_TRAP)) {
                    uint32_t equip_kind = CALL(Card_Kind, GAME_VAR(uint16_t, target) & 0xfff) & 0xffff;
                    int add_bonus = 0;
                    if (equip_kind >= KIND_PARALYZING_POTION) {
                        if (equip_kind > KIND_LIGHTNING_BLADE) {
                            switch (equip_kind) {
                            case KIND_UNITED_WE_STAND: {
                                atk_equip += (int32_t)CALL(Field_CountMonstersIf, from_player, 1, 0) * 800;
                                def_equip += (int32_t)CALL(Field_CountMonstersIf, from_player, 1, 0) * 800;
                                break;
                            }
                            case KIND_MAGE_POWER: {
                                atk_equip += (int32_t)CALL(Field_CountSpells, from_player, 0, 0, 1) * 500;
                                def_equip += (int32_t)CALL(Field_CountSpells, from_player, 0, 0, 1) * 500;
                                break;
                            }
                            case KIND_CYCLON_LASER:
                                add_bonus = 1;
                                break;
                            case KIND_DRAGONIC_ATTACK: {
                                uint32_t race = CALL(Monster_RaceWithout, player, idx, (uint32_t)GAME_VAR(uint16_t,
                                    target + 4));
                                if ((uint16_t)race == 0xf) {
                                    atk_equip += 500;
                                    def_equip += 500;
                                }
                                break;
                            }
                            default:
                                break;
                            }
                        } else if (equip_kind == KIND_LIGHTNING_BLADE) {
                            add_bonus = 1;
                        } else if (equip_kind > KIND_SWORD_OF_DRAGONS_SOUL) {
                            if (equip_kind == KIND_BEAST_OF_GILFER ||
                                equip_kind == KIND_MASK_OF_BRUTALITY) add_bonus = 1;
                        } else if (equip_kind == KIND_SWORD_OF_DRAGONS_SOUL) {
                            add_bonus = 1;
                        } else if (equip_kind == KIND_RING_OF_MAGNETISM) {
                            add_bonus = 1;
                        } else if (equip_kind == KIND_STIM_PACK) {
                            int32_t turns = (int32_t)((GAME_VAR(uint8_t, target + 6) >> 2) & 0xf);
                            atk_equip += 700 - turns * 200;
                        }
                    } else if (equip_kind == KIND_GERM_INFECTION) {
                        if ((uint8_t)out->flags != 7) {
                            int32_t turns = (int32_t)((GAME_VAR(uint8_t, target + 6) >> 2) & 0xf);
                            atk_equip += turns * -300;
                        }
                    } else if (equip_kind > KIND_MEGAMORPH) {
                        if (equip_kind > KIND_7_COMPLETED) {
                            if (equip_kind == KIND_BURNING_SPEAR || equip_kind == KIND_GUST_FAN ||
                                equip_kind == KIND_SWORD_OF_DEEP_SEATED) add_bonus = 1;
                        } else if (equip_kind == KIND_7_COMPLETED) {
                            if ((uint8_t)out->flags == 7) {
                                uint32_t counter = GAME_VAR(uint16_t, target + 8);
                                if (counter == 1) atk_equip += 700;
                                else if (counter == 2) def_equip += 700;
                            }
                        } else if (equip_kind == KIND_METALMORPH || equip_kind == KIND_BRIGHT_CASTLE) {
                            add_bonus = 1;
                        }
                    } else if (equip_kind == KIND_MEGAMORPH) {
                        uint32_t other = (0xffffffffu - from_player) & 1;
                        uint32_t other_offset = other * 0xd44;
                        if (GAME_VAR(uint16_t, ADDR(Player_LifePoints) + equip_offset) < GAME_VAR(uint16_t,
                            ADDR(Player_LifePoints) + other_offset)) {
                            out->atk = (int32_t)((CALL(Card_Attack, (uint32_t)out->id) & 0xffff) << 1);
                        }
                        if (GAME_VAR(uint16_t, ADDR(Player_LifePoints) + equip_offset) > GAME_VAR(uint16_t,
                            ADDR(Player_LifePoints) + other_offset)) {
                            out->atk = (int32_t)CALL(Half_RoundUp, CALL(Card_Attack, (uint32_t)out->id) & 0xffff);
                        }
                    } else if (equip_kind > KIND_POWER_OF_KAISHIN) {
                        if (equip_kind == KIND_KUNAI_WITH_CHAIN || equip_kind == KIND_SALAMANDRA) add_bonus = 1;
                    } else {
                        if (equip_kind >= KIND_MALEVOLENT_NUZZLER || (equip_kind >= KIND_LEGENDARY_SWORD &&
                            (equip_kind <= KIND_CYBER_SHIELD || equip_kind == KIND_MYSTICAL_MOON))) add_bonus = 1;
                    }
                    if (add_bonus) {
                        CALL(Equip_AddBonus, (uint32_t)(uintptr_t)out, GAME_VAR(uint32_t, target) & 0xfff,
                                   (uint32_t)(uintptr_t)&atk_equip, (uint32_t)(uintptr_t)&def_equip);
                    }
                }
                if ((uint16_t)CALL(Card_Kind, (uint32_t)out->id) == KIND_PETIT_MOTH &&
                    (uint16_t)CALL(Card_Kind, GAME_VAR(uint16_t, target) & 0xfff) == KIND_COCOON_OF_EVOLUTION) {
                    out->atk = 0;
                    out->def = 2000;
                }
                break;
            }
            case LINK_TARGET:
            case LINK_WHILE_OUT:
            case 7:
            case LINK_FIELD: {
                uint32_t target_side = from_player & 1;
                uint32_t target = ADDR(Place_Card) + from_place * 0x90 + target_side * 0xd44;
                uint32_t target_word = GAME_VAR(uint32_t, target);
                if ((target_word & 0xfff) != 0 && (GAME_VAR(uint8_t, target + 0x8c) & 0x20) == 0 &&
                    CALL(Card_IsProhibited, target_word & 0xfff, ((target_word >> 12) & 1) +
                        ((target_word >> 24) & 0x7f) * 2) == 0) {
                    uint32_t target_kind = CALL(Card_Kind, GAME_VAR(uint16_t, target) & 0xfff) & 0xffff;
                    int take_field = 0;
                    if (target_kind > KIND_THE_SEAL_OF_ORICHALCOS) {
                        if (target_kind == KIND_SHADOW_SPELL) {
                            atk_total -= 700;
                        } else if (target_kind == KIND_FAIRY_BOX) {
                            atk_mark = 0;
                            atk_equip = 0;
                            out->atk = 0;
                            atk_total = 0;
                        }
                    } else if (target_kind >= KIND_GAIA_POWER) {
                        take_field = 1;
                    } else if (target_kind > KIND_YAMI) {
                        if (target_kind == KIND_CHORUS_OF_SANCTUARY) take_field = 1;
                    } else if (target_kind >= KIND_FOREST) {
                        take_field = 1;
                    } else if (target_kind == KIND_CASTLE_OF_DARK_ILLUSIONS) {
                        if ((uint8_t)out->flags == 2) {
                            atk_total += 200;
                            def_bonus += 200;
                        }
                    }
                    if (take_field) {
                        atk_total += field_atk;
                        def_bonus += field_def;
                        field_def = 0;
                        field_atk = 0;
                    }
                }
                break;
            }
            case LINK_MARK:
            case LINK_LASTING_MARK:
            case LINK_STATS_MARK: {
                uint32_t marker_bits = link_from & 0xe000;
                if (marker_bits > 0x6000) {
                    if (marker_bits == 0x8000) {
                        out->atk = (int32_t)((link_from & 0x1fff) * 10);
                        atk_mark = 0;
                        atk_equip = 0;
                        atk_total = 0;
                    }
                } else if (marker_bits == 0x6000) {
                    uint32_t named = link_from & 0x1fff;
                    out->atk = (int32_t)(CALL(Card_Attack, named) & 0xffff);
                    out->def = (int32_t)(CALL(Card_Defense, named) & 0xffff);
                } else if (marker_bits == 0) {
                    uint32_t mark_kind = CALL(Card_Kind, link_from) & 0xffff;
                    if (mark_kind > KIND_THE_EYE_OF_TIMAEUS) {
                        if (mark_kind > KIND_MASK_OF_WEAKNESS) {
                            if (mark_kind == KIND_BAZOO_THE_SOUL_EATER) atk_mark += (int32_t)link_value * 300;
                            else if (mark_kind == KIND_ZOMBYRA_THE_DARK) atk_mark -= 200;
                            else if (mark_kind == KIND_DEAL_OF_PHANTOM) atk_mark += (int32_t)link_value * 100;
                        } else if (mark_kind == KIND_MASK_OF_WEAKNESS) {
                            atk_mark -= 700;
                        } else {
                            switch (mark_kind) {
                            case KIND_GRACEFUL_DICE:
                                atk_mark += (int32_t)link_value * 100;
                                def_mark += (int32_t)link_value * 100;
                                break;
                            case KIND_SKULL_DICE:
                                atk_mark -= (int32_t)link_value * 100;
                                def_mark -= (int32_t)link_value * 100;
                                break;
                            case KIND_ROCKET_WARRIOR:
                                atk_mark -= 500;
                                break;
                            case KIND_SLATE_WARRIOR:
                            case KIND_DARK_JEROID:
                            case KIND_RIGRAS_LEEVER:
                                if (type == LINK_LASTING_MARK) {
                                    atk_mark -= 500;
                                    def_mark -= 500;
                                }
                                break;
                            default:
                                break;
                            }
                        }
                    } else if (mark_kind == KIND_THE_EYE_OF_TIMAEUS) {
                        out->atk = (int32_t)((CALL(Card_Attack, (uint32_t)out->id) & 0xffff) << 1);
                    } else if (mark_kind > KIND_CASTLE_WALLS) {
                        if (mark_kind == KIND_RUSH_RECKLESSLY) atk_mark += 700;
                        else if (mark_kind == KIND_THE_RELIABLE_GUARDIAN) def_mark += 700;
                        else if (mark_kind == KIND_SNAKE_FANG) def_mark -= 500;
                    } else if (mark_kind == KIND_CASTLE_WALLS) {
                        def_mark += 500;
                    } else if (mark_kind > KIND_THE_CLAW_OF_HERMOS) {
                        if (mark_kind == KIND_REINFORCEMENTS) atk_mark += 500;
                    } else if (mark_kind == KIND_THE_CLAW_OF_HERMOS) {
                        if (link_value == 0) {
                            int32_t sum = out->atk + atk_total + atk_mark + atk_equip;
                            out->atk = (int32_t)CALL(Half_RoundUp, (uint32_t)sum);
                            atk_mark = 0;
                            atk_equip = 0;
                            atk_total = 0;
                        } else {
                            int32_t sum = out->atk + atk_total + atk_mark + atk_equip;
                            atk_mark = 0;
                            atk_equip = 0;
                            atk_total = 0;
                            out->atk = sum * 2;
                        }
                    } else if (mark_kind == KIND_PUMPKING_THE_KING_OF_GHOSTS) {
                        atk_total += 100;
                        def_bonus += 100;
                    } else if (mark_kind == KIND_JURRAC_TYRANNUS) {
                        atk_mark += 700;
                    }
                } else if (marker_bits == 0x4000) {
                    int32_t points = (int32_t)((link_from & 0x1fff) * 5);
                    if (link_value == 0) {
                        atk_mark = 0;
                        atk_equip = 0;
                        atk_total = 0;
                        out->atk = points;
                    } else {
                        out->atk += points;
                    }
                }
                break;
            }
            case LINK_EQUIP_MARK: {
                uint32_t target_side = from_player & 1;
                uint32_t target = ADDR(Place_Card) + from_place * 0x90 + target_side * 0xd44;
                if ((GAME_VAR(uint32_t, target) & 0xfff) != 0 && (GAME_VAR(uint8_t, target + 0x8c) & 0x20) == 0 &&
                    (Duel_Flags & 0x10000) == 0 && (Duel_Flags & 0x10) == 0) {
                    atk_equip += 200;
                }
                break;
            }
            case LINK_ABSORBED: {
                uint32_t own_kind = CALL(Card_Kind, (uint32_t)out->id) & 0xffff;
                if (own_kind == KIND_RELINQUISHED || own_kind == KIND_THOUSAND_EYES_RESTRICT) {
                    uint32_t target_side = from_player & 1;
                    uint32_t target = ADDR(Place_Card) + from_place * 0x90 + target_side * 0xd44;
                    if ((GAME_VAR(uint8_t, target + 6) & 2) != 0) {
                        out->atk = (int32_t)(CALL(Card_Attack, GAME_VAR(uint16_t, target) & 0xfff) & 0xffff);
                        out->def = (int32_t)(CALL(Card_Defense, GAME_VAR(uint16_t, target) & 0xfff) & 0xffff);
                        def_mark = 0;
                        atk_mark = 0;
                    } else {
                        out->atk = 0;
                        out->def = 0;
                        def_mark = 0;
                        atk_mark = 0;
                    }
                }
                break;
            }
            default:
                break;
            }
            i++;
        } while (i < (int32_t)GAME_VAR(uint16_t, place + 0xa));
    }

    {
        uint32_t swaps = CALL(Place_CountMarks, player, idx, KIND_SHIELD_SWORD);
        if ((swaps & 1) != 0) {
            int32_t attack = out->atk;
            out->atk = out->def;
            out->def = attack;
        }
    }

    if ((Duel_Flags & 0x100000) != 0) {     /* Reverse Trap */
        out->atk -= atk_total + atk_mark + atk_equip;
        out->def -= def_bonus + def_mark + def_equip;
    } else {
        out->atk += atk_total + atk_mark + atk_equip;
        out->def += def_bonus + def_mark + def_equip;
    }
    if (out->atk < 0) out->atk = 0;
    if (out->def < 0) out->def = 0;

    {
        int32_t halvings = (int32_t)CALL(Place_CountAffecting, player, idx, KIND_MIRROR_WALL);
        if (halvings - 1 >= 0) {
            do {
                out->atk = (int32_t)CALL(Half_RoundUp, (uint32_t)out->atk);
                halvings--;
            } while (halvings != 0);
        }
    }
}

/* the player whose field spell changes this monster, -1 if none */
GAME_FN(0x56f430, CDECLCALL, uint32_t, Monster_FindFieldSpell, (uint32_t player, int32_t place)) {
    Place *monster = PLACE_OF(player, place);

    if (monster->card.id == 0)
        return 0xffffffff;

    uint32_t race = CALL(Monster_Race, player, place) & 0xffff;
    uint32_t attribute = CALL(Monster_Attribute, player, place) & 0xffff;

    if (place >= PLACE_SPELL)
        return 0xffffffff;
    if (!monster->face_up)
        return 0xffffffff;
    if (CALL(Monster_IgnoresSpells, player, place) != 0)
        return 0xffffffff;

    for (int32_t other = 0; other < 2; other++) {
        Place *field = &PLAYERS[other & 1].places[PLACE_FIELD];
        uint32_t field_card = field->card.id;
        if (field_card == 0)
            continue;
        if (field->negated)
            continue;
        if (!field->face_up)
            continue;

        uint32_t kind = CALL(Card_Kind, field_card) & 0xffff;
        if ((int32_t)kind > KIND_CHORUS_OF_SANCTUARY) {
            if ((int32_t)kind < KIND_GAIA_POWER || (int32_t)kind > KIND_THE_SEAL_OF_ORICHALCOS)
                continue;
            if (attribute == 0 || (int32_t)attribute >= 7)
                continue;
            uint32_t field_kind = CALL(Card_Kind, field_card) & 0xffff;
            if (Monster_FieldAttributeBoosts[attribute + field_kind * 8 - KIND_GAIA_POWER * 8] != 0)
                return other;
        } else if (kind == KIND_CHORUS_OF_SANCTUARY) {
            if (monster->defense)
                return other;
        } else {
            if ((int32_t)kind < KIND_FOREST || (int32_t)kind > KIND_YAMI)
                continue;
            if (race == 0 || (int32_t)race >= 0x15)
                continue;
            uint32_t field_kind = CALL(Card_Kind, field_card) & 0xffff;
            if (Monster_FieldRaceBoosts[race + (field_kind - KIND_FOREST) * 24] != 0)
                return other;
        }
    }
    return 0xffffffff;
}

/* whether the monster in place is strengthened by one of the other player's face up cards */
GAME_FN(0x56f5c0, CDECLCALL, uint32_t, Monster_IsBoostedBy, (uint32_t player, int32_t place, uint32_t other_player, int32_t other_place)) {
    uint32_t attribute = CALL(Monster_Attribute, player, place) & 0xffff;
    if (attribute == 0 || (int32_t)attribute >= 7)
        return 0;
    if (other_place >= 5)
        return 0;
    if ((GAME_VAR(uint8_t, ADDR(Place_Flags) + (other_player & 1) * 0xd44 + other_place * 0x90) & 2) == 0)
        return 0;
    if (place >= 5)
        return 0;
    if ((GAME_VAR(uint8_t, ADDR(Place_Flags) + (player & 1) * 0xd44 + place * 0x90) & 2) == 0)
        return 0;
    uint32_t entry = ADDR(Monster_FieldAttributeBoosts2);
    uint32_t boost = ADDR(Monster_FieldAttributeBoosts2) + attribute * 2;
    do {
        int32_t spell_id = (int32_t)GAME_VAR(int16_t, entry);
        uint32_t active = CALL(Place_HasActive, other_player, other_place, spell_id);
        if (active != 0 && GAME_VAR(int16_t, boost) != 0)
            return 1;
        entry += 0x10;
        boost += 0x10;
    } while ((int32_t)entry < ADDR(Duel_KeyCardKinds));
    return 0;
}

GAME_FN(0x56f690, CDECLCALL, uint32_t, Monster_Attack, (uint32_t player, uint32_t place)) {
    uint32_t stats[3];
    CALL(Monster_CalcStats, player, place, stats);
    return stats[1];
}

/* Monster_CalcStats writes its result over this frame, which is scratch by now */
GAME_FN(0x56f6b0, CDECLCALL, uint32_t, Monster_Defense, (uint32_t player, int32_t place)) {
    uint32_t *stats = (uint32_t *)guest_frame();
    CALL(Monster_CalcStats, player, place, stats);
    return stats[2];
}

GAME_FN(0x56f6d0, CDECLCALL, uint32_t, Monster_Race, (uint32_t player, uint32_t place)) {
    return CALL(Monster_RaceWithout, player, place, 0xffffffff);
}

/* its race if the card put down as number without_stamp weren't there */
GAME_FN(0x56f6f0, CDECLCALL, uint32_t, Monster_RaceWithout, (uint32_t player, int32_t place, uint32_t without_stamp)) {
    uint32_t best_stamp = 0;
    Place *monster = PLACE_OF(player, place);
    uint32_t id = monster->card.id;
    uint32_t ignores_spells = CALL(Monster_IgnoresSpells, player, place);
    if ((uint16_t)id == 0)
        return 0;
    uint32_t race = CALL(Card_Type, id);
    /* only a face-up monster in a monster zone is touched by the cards looked for below */
    if (place >= 5 || !monster->face_up)
        return race;
    int32_t side = 0;
    do {
        int32_t zone = 0;
        do {
            Place *other = &PLAYERS[side & 1].places[zone];
            if (other->card.id != 0 && (uint16_t)CALL(Card_Kind, other->card.id) == KIND_PARASITE_PARACIDE
                && other->face_up) {
                int32_t mark = CALL(Place_FindMark, side, zone, KIND_PARASITE_PARACIDE);
                /* the mark's value is the player the Parasite works for */
                if (mark >= 0 && other->links[mark].value == player) {
                    uint16_t stamp = other->stamp;
                    if (stamp > (uint16_t)best_stamp && stamp != without_stamp) {
                        best_stamp = stamp;
                        race = 0xa;     /* Insect */
                    }
                }
            }
            Place *spell = &PLAYERS[side & 1].places[PLACE_SPELL + zone];
            if (spell->card.id != 0 && (uint16_t)CALL(Card_Kind, spell->card.id) == KIND_DNA_SURGERY
                && spell->face_up && !spell->negated && !spell->in_use) {
                uint16_t stamp = spell->stamp;
                if (stamp > (uint16_t)best_stamp && stamp != without_stamp) {
                    uint16_t declared = spell->value;
                    if (declared != 0) {
                        best_stamp = stamp;
                        race = declared;
                    }
                }
            }
        } while (++zone < 5);
    } while (++side < 2);

    for (int32_t i = 0; i < monster->link_count; i++) {
        uint16_t from = monster->link_from[i];
        uint32_t from_player = from & 0xff;
        uint32_t from_place = from >> 8;
        if (monster->links[i].type != LINK_EQUIP)
            continue;
        Place *equip = PLACE_OF(from_player, from_place);
        if (equip->card.id == 0 || equip->negated)
            continue;
        if (Duel_Flags & (1 << DUEL_FLAG_NO_EQUIPS_TODAY) || Duel_Flags & (1 << DUEL_FLAG_NO_EQUIPS))
            continue;
        if (ignores_spells != 0 && (uint16_t)CALL(Card_Type, FIELD(uint16_t, equip, 0) & 0xfff) != TYPE_TRAP)
            continue;
        if ((uint16_t)CALL(Card_Kind, FIELD(uint16_t, equip, 0) & 0xfff) == KIND_DRAGONIC_ATTACK) {
            uint16_t stamp = equip->stamp;
            if (stamp > (uint16_t)best_stamp && stamp != without_stamp)
                race = 1;       /* Dragon */
        }
    }
    return race & 0xffff;
}

/* a monster's attribute; an equip link from Scroll of Bewitchment replaces it */
GAME_FN(0x56f9e0, CDECLCALL, uint32_t, Monster_Attribute, (uint32_t player, int32_t place)) {
    Place *here = PLACE_OF(player, place);
    uint32_t card_id = here->card.id;
    uint32_t ignores = CALL(Monster_IgnoresSpells, player, place);
    uint32_t attribute;

    if (card_id == 0)
        return ignores & 0xffff0000;

    attribute = CALL(Card_Attribute, card_id);
    if (place < 5 && here->face_up) {
        /* link - 0x40 in the original is the link_from entry belonging to a Link */
        for (uint32_t i = 0; i < here->link_count; i++) {
            uint16_t from = here->link_from[i];
            Place *equip = PLACE_OF(from & 1, (from >> 8) & 0xff);
            if (here->links[i].type == LINK_EQUIP
                && equip->card.id != 0
                && !equip->negated
                && (DUEL.flags & (1 << DUEL_FLAG_NO_EQUIPS_TODAY)) == 0
                && (DUEL.flags & (1 << DUEL_FLAG_NO_EQUIPS)) == 0
                && (ignores == 0 || (uint16_t)CALL(Card_Type, equip->card.id) == TYPE_TRAP)
                && (uint16_t)CALL(Card_Kind, equip->card.id) == KIND_SCROLL_OF_BEWITCHMENT) {
                attribute = (attribute & 0xffff0000) | equip->value;
            }
        }
    }
    return attribute;
}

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

/* works out a monster's stats as if it were face up, without really turning it up */
GAME_FN(0x5add60, CDECLCALL, void, Monster_CalcStatsTurnedUp, (uint32_t player, int32_t idx, void *out)) {
    volatile uint16_t *flags = (volatile uint16_t *)(ADDR(Place_Flags) + (player & 1) * 0xd44 + idx * 0x90);
    if ((*flags & 2) == 0) {
        *flags = (uint16_t)(*flags | 2);
        CALL(Monster_CalcStats, player, idx, out);
        *flags = (uint16_t)(*flags & 0xfffd);
        return;
    }
    CALL(Monster_CalcStats, player, idx, out);
}
