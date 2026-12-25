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
            uint8_t phase = GAME_VAR(uint8_t, ADDR(Duel_Phase));
            if (player != (uint32_t)(phase & 1)) break;
            if ((phase & 0xe) == 6) atk_bonus = 300;
            break;
        }
        case KIND_REDOX_DRAGON_RULER_OF_BOULDERS: {
            uint8_t phase = GAME_VAR(uint8_t, ADDR(Duel_Phase));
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
        uint8_t phase = GAME_VAR(uint8_t, ADDR(Duel_Phase));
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
                if ((uint16_t)(GAME_VAR(uint8_t, ADDR(Duel_Terrain)) & 0xf) == (uint16_t)terrain) {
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
