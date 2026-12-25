/* Lasting effects of cards on the table, what is negated */
#include "../../types/events.h"

/* continuous and equip cards, they only work while they're out */
GAME_FN(0x598b50, CDECLCALL, uint32_t, Card_IsLasting, (uint32_t player, int32_t place, int32_t kind)) {
    if (kind == 0) return 0;
    if (place >= 5 && place < 10 && CALL(Card_IsMonster, kind) != 0) return 1;
    if ((CALL(Card_SpellIcon, kind) & 0xffff) == 3) {
        if (place <= 4) return 0;
        if (place > 10) return 1;
        return PLACE_OF(player, place)->face_up;
    }
    uint16_t id = (uint16_t)CALL(Card_Kind, kind);
    if (id == KIND_KUNAI_WITH_CHAIN || id == KIND_METALMORPH || id == KIND_THE_MASK_OF_REMNANTS) {
        if (place >= 5 && place < 10) {
            Place *spot = PLACE_OF(player, place);
            if (spot->face_up && !spot->in_use) return 1;
        }
    }
    return 0;
}

GAME_FN(0x598c40, CDECLCALL, uint32_t, Card_IsNegated, (uint32_t player, int32_t place, uint32_t card_id)) {
    uint32_t res = 0;

    if ((uint16_t)CALL(Card_Type, card_id) == TYPE_TRAP) {
        if (DUEL.flags & (1 << DUEL_FLAG_NO_TRAPS)) res = 1;
    } else {
        if (place <= 4) {
            if (CALL(Card_HasFlipEffect, card_id, 0xffffffff) != 0 &&
                (DUEL.flags & (1 << DUEL_FLAG_NO_FLIP_EFFECTS))) {
                return 1;
            }
            return 0;
        }
        if (DUEL.flags & (1 << DUEL_FLAG_NO_SPELLS)) res = 1;
    }

    if ((uint16_t)CALL(Card_SpellIcon, card_id) == 3 ||
        CALL(Card_IsLasting, player, place, card_id) != 0) {
        uint32_t flags = DUEL.flags;
        if ((flags & (1 << DUEL_FLAG_NO_EQUIPS)) || (flags & (1 << DUEL_FLAG_NO_EQUIPS_TODAY))) res = 1;
    }

    if ((uint16_t)CALL(Card_Kind, card_id) == KIND_SORCERER_OF_DARK_MAGIC) {
        if (CALL(Field_CountActiveBoth, KIND_JINZO) == 0) res = 0;
    }

    {
        uint16_t icon = (uint16_t)CALL(Card_SpellIcon, card_id);
        int set = 0;
        if (icon == 2) {
            if (DUEL.flags & (1 << DUEL_FLAG_NO_FIELD_SPELLS_TODAY)) set = 1;
        } else if (icon == 4) {
            uint16_t type = (uint16_t)CALL(Card_Type, card_id);
            if (type == TYPE_TRAP) {
                if (DUEL.flags & (1 << DUEL_FLAG_NO_LASTING_TRAPS_TODAY)) set = 1;
            } else if (type == TYPE_SPELL) {
                if (DUEL.flags & (1 << DUEL_FLAG_NO_LASTING_SPELLS_TODAY)) set = 1;
            }
        }
        if (set) res = 1;
    }

    if ((uint16_t)CALL(Card_Kind, card_id) == KIND_SPIRITUALISM) res = 0;
    return res;
}

/* Jinzo, Sorcerer of Dark Magic, Imperial Order, The Emperor's Holiday and Harpie Lady 2 */
GAME_FN(0x598d70, CDECLCALL, uint32_t, Field_UpdateNegation, (void)) {
    uint32_t no_flip_effects = 0;
    uint32_t lasting_traps_off = (DUEL.flags >> DUEL_FLAG_NO_LASTING_TRAPS_TODAY) & 1;
    uint32_t changed = 0;
    uint32_t no_traps = 0;
    uint32_t no_spells = 0;
    uint32_t no_equips = 0;

    if (CALL(Field_CountActiveBoth, KIND_JINZO) != 0) {
        no_traps = 1;
    } else if (lasting_traps_off == 0) {
        if (CALL(Field_CountFaceUpBoth, KIND_SORCERER_OF_DARK_MAGIC) != 0) {
            no_traps = 1;
        } else {
            if (CALL(Field_CountFaceUpBoth, KIND_IMPERIAL_ORDER) != 0) no_spells = 1;
            if (CALL(Field_CountFaceUpBoth, KIND_THE_EMPERORS_HOLIDAY) != 0) no_equips = 1;
            if (CALL(Field_CountFaceUpBoth, KIND_HARPIE_LADY_2) != 0) no_flip_effects = 1;
        }
    }

    CALL(Duel_ChangeFlag, DUEL_FLAG_NO_TRAPS, no_traps);
    CALL(Duel_ChangeFlag, DUEL_FLAG_NO_SPELLS, no_spells);
    CALL(Duel_ChangeFlag, DUEL_FLAG_NO_EQUIPS, no_equips);
    CALL(Duel_ChangeFlag, DUEL_FLAG_NO_FLIP_EFFECTS, no_flip_effects);

    for (int32_t side = 0; side < 2; side++) {
        uint32_t base = ADDR(Place_Card) + (uint32_t)(side & 1) * 0x351 * 4;
        for (int32_t i = 0; i <= 10; i++, base += 0x90) {
            uint32_t card = GAME_VAR(uint32_t, base) & 0xfff;
            if (card != 0 && (GAME_VAR(uint8_t, base + 6) & 2) != 0) {
                uint32_t negated = CALL(Card_IsNegated, side, i, card);
                uint8_t state = GAME_VAR(uint8_t, base + 0x8c);
                if (negated == 0) {
                    if (state & 0x20) {
                        CALL(Place_ChangeFlag, side, i, PLACE_FLAG_NEGATED, 0);
                        changed = 1;
                        CALL(Field_RunProhibition, side, i);
                    }
                } else if (!(state & 0x20)) {
                    CALL(Place_ChangeFlag, side, i, PLACE_FLAG_NEGATED, 1);
                    changed = 1;
                }
            }
        }
    }
    return changed;
}

GAME_FN(0x59c8d0, CDECLCALL, void, Standby_CastleOfDarkIllusions, (uint32_t player, uint32_t place)) {
    const uint8_t *base = (const uint8_t *)ADDR(Place_Flags);
    uint32_t idx = place * 0x90 + (player & 1) * 0xd44;
    uint16_t flags = *(const uint16_t *)(base + idx);
    if ((flags & 0x200) != 0) return;
    if ((uint8_t)(flags & 0x3c) >= 0x10) return;
    uint32_t event = ((player != 0) ? 0x8000 : 0) | 0x8b;
    if ((*(const uint8_t *)(base + (ADDR(Place_State) - ADDR(Place_Flags)) + idx) & 0x20) != 0) {
        CALL(Event_Post, event, place, 1, 0);
        return;
    }
    uint32_t card = *(const uint16_t *)(base + (ADDR(Place_Card) - ADDR(Place_Flags)) + idx) & 0xfff;
    CALL(Event_ShowEffect, player, card, place);
    CALL(Event_Post, event, place, 1, 0);
    for (uint32_t side = 0; side < 2; side++) {
        for (uint32_t i = 0; i < 5; i++) {
            const uint8_t *p = base + (side & 1) * 0xd44 + i * 0x90;
            if ((*(const uint32_t *)(p - 6) & 0xfff) == 0) continue;
            if ((*p & 2) == 0) continue;
            if ((uint16_t)CALL(Monster_Race, side, i) != 2) continue;
            if ((int32_t)CALL(Place_FindLink, side, i, player, place) < 0) continue;
            uint32_t from = ((place & 0xff) << 8) | (player & 0xff);
            uint32_t to = ((i & 0xff) << 8) | (side & 0xff);
            CALL(Event_AddLink, player, from, to, 6);
        }
    }
}

GAME_FN(0x59ca20, CDECLCALL, void, Field_RunCastleOfDarkIllusions, (uint32_t player)) {
    if ((int32_t)CALL(Field_CountFaceUpBoth, KIND_CASTLE_OF_DARK_ILLUSIONS) <= 0) return;
    for (uint32_t side = 0; side < 2; side++) {
        for (uint32_t i = 0; i < 5; i++) {
            uint16_t id = (uint16_t)CALL(Card_FromKind, KIND_PUMPKING_THE_KING_OF_GHOSTS);
            Place *place = PLACE_OF(side, i);
            if (place->card.id != id || !place->face_up) continue;
            if (place->ready) {
                CALL(Event_ShowEffect, side, place->card.id, i);
                CALL(Event_Post, EVENT_OF(side, EVENT_SET_EFFECT_READY), i, 0, 0);
            }
            if (side == player && place->turns < 4) {
                CALL(Event_ShowEffect, side, place->card.id, i);
                CALL(Event_Post, EVENT_OF(side, EVENT_COUNT_TURNS), i, 1, 0);
            }
        }
    }
}

/* 500 life for each one out when a monster is summoned */
GAME_FN(0x59cb10, CDECLCALL, void, Field_RunJenis, (uint32_t side, int32_t idx)) {
    for (int32_t pass = 0; pass < 2; pass++) {
        uint32_t s = pass == 0 ? side : 1 - side;
        for (int32_t i = 0; i < 5; i++) {
            if ((s != side || i != idx) && CALL(Place_HasActive, s, i, KIND_JENIS_LIGHTSWORN_MENDER) != 0) {
                Place *place = PLACE_OF(s, i);
                CALL(Event_ShowEffect, s, place->card.id, i);
                CALL(Player_GainLife, s, 500);
            }
        }
    }
}

/* Dragon Capture Jar: while it is active, every face-up dragon in attack position turns to defense */
GAME_FN(0x59cbb0, CDECLCALL, uint32_t, Field_RunDragonCaptureJar, (void)) {
    uint32_t turn_player = Duel_Phase & 1;
    uint32_t found = 0;
    int32_t count = (int32_t)CALL(Field_CountActiveBoth, KIND_DRAGON_CAPTURE_JAR);
    uint32_t player, place;
    if (count <= 0) return 0;
    for (player = 0; (int32_t)player < 2; player++) {
        uint32_t flags_addr = ADDR(Place_Flags) + (player & 1) * 0xd44;
        for (place = 0; (int32_t)place < 5; place++, flags_addr += 0x90) {
            uint16_t flags;
            if ((GAME_VAR(uint32_t, flags_addr - 6) & 0xfff) == 0) continue;    /* no card in this place */
            flags = GAME_VAR(uint16_t, flags_addr);
            if (!(flags & 2)) continue;         /* not face up */
            if (flags & 1) continue;            /* in defense position */
            if ((uint16_t)CALL(Monster_Race, player, place) == 1) found = 1;    /* a dragon */
        }
    }
    if (!found) return 0;
    {
        uint32_t event = (1 - turn_player) ? 0xffffffff : 0;
        event = (event & 0x8000) | EVENT_SHOW_WORKING;
        CALL(Event_Post, event, KIND_DRAGON_CAPTURE_JAR, 1, 0);
    }
    for (player = 0; (int32_t)player < 2; player++) {
        uint32_t flags_addr = ADDR(Place_Flags) + (player & 1) * 0xd44;
        for (place = 0; (int32_t)place < 5; place++, flags_addr += 0x90) {
            uint16_t flags;
            if ((GAME_VAR(uint32_t, flags_addr - 6) & 0xfff) == 0) continue;
            flags = GAME_VAR(uint16_t, flags_addr);
            if (!(flags & 2)) continue;
            if (flags & 1) continue;
            if ((uint16_t)CALL(Monster_Race, player, place) == 1) {
                uint32_t jar_id = CALL(Card_FromKind, KIND_DRAGON_CAPTURE_JAR) & 0xffff;
                CALL(Monster_SwitchPositionBy, player, place, 0, 0, jar_id);
            }
        }
    }
    return 1;
}

/* when Jinzo is summoned */
GAME_FN(0x59ccf0, CDECLCALL, void, Field_NegateTraps, (void)) {
    uint32_t group;

    for (group = 0; group < 2; group++) {
        uint32_t index;
        uint32_t player_bit = group & 1;
        uint32_t offset = player_bit + player_bit * 2;
        uint8_t *flags;

        offset = offset + offset * 8;
        offset <<= 1;
        offset -= player_bit;
        offset <<= 4;
        offset += player_bit;
        flags = (uint8_t *)ADDR(SpellPlace_Flags) + offset * 4;

        for (index = 5; index < 10; index++) {
            uint32_t kind = *(uint16_t *)(flags - 6) & 0xfff;

            if (kind != 0 && (*flags & 2) != 0) {
                if ((uint16_t)CALL(Card_Type, kind) == TYPE_TRAP) {
                    CALL(Event_Post, EVENT_OF(group, EVENT_NEGATE_PLACE), index, 1, 0);
                }
            }

            flags += 0x90;
        }
    }
}

/* Call of the Dark sends the monsters marked by Monster Reborn to the graveyard */
GAME_FN(0x59cd70, CDECLCALL, uint32_t, Field_RunCallOfTheDark, (void)) {
    if (CALL(Field_CountActiveBoth, KIND_CALL_OF_THE_DARK) == 0)
        return 0;

    uint32_t mask = 0;
    for (uint32_t player = 0; player < 2; player++) {
        for (uint32_t place_number = 0; place_number < 5; place_number++) {
            if (CALL(Place_HasMark, player, place_number, KIND_MONSTER_REBORN) != 0)
                mask |= 1u << (player * 16 + place_number);
        }
    }
    if (mask == 0)
        return 0;

    uint32_t arg = (uint32_t)(uint16_t)((uint32_t)GAME_VAR(uint16_t, ADDR(Duel_Phase)) << 15 | 0x1e);
    CALL(Event_Post, arg, KIND_CALL_OF_THE_DARK, 1, 0);

    for (uint32_t k = 0; k < 2; k++) {
        uint32_t side = (Duel_Phase & 1) ^ k;
        uint32_t other = 1 - side;
        uint32_t flag = ((int32_t)CALL(Field_CountActive, other, KIND_CALL_OF_THE_DARK) > 0) ? 1 : 0;
        uint32_t idx = side << 4;
        for (uint32_t place_number = 0; place_number < 5; place_number++) {
            if (mask & (1u << idx)) {
                uint32_t card_id = CALL(Card_FromKind, KIND_CALL_OF_THE_DARK) & 0xffff;
                CALL(Place_SendToGrave, side, place_number, flag, card_id);
            }
            idx++;
        }
    }
    return 1;
}

/* Posts Magic Thorn's effect for the opponent's spell places */
GAME_FN(0x59ce90, CDECLCALL, void, Field_CountMagicThorn, (int32_t side, uint32_t arg)) {
    uint32_t inv = 1 - (uint32_t)side;
    Place *place = PLACE_OF(inv, 5);
    for (uint32_t place_number = 5; place_number < 10; place_number++, place++) {
        if ((uint16_t)CALL(Card_Kind, place->card.id) == KIND_MAGIC_THORN &&
            place->face_up && !place->negated && !place->in_use)
            CALL(Event_Post, EVENT_OF(inv, EVENT_SET_VALUE), place_number, arg, 1);
    }
}

/* Runs Magic Thorn's damage for each face-up Magic Thorn */
GAME_FN(0x59cf30, CDECLCALL, uint32_t, Field_RunMagicThorn, (void)) {
    uint32_t result = 0;
    for (uint32_t n = 0; n < 2; n++) {
        uint32_t side = n ^ DUEL.phase.player;
        Place *place = PLACE_OF(side, 5);
        for (uint32_t place_number = 5; place_number < 10; place_number++, place++) {
            uint32_t card_id = place->card.id;
            uint16_t kind = (uint16_t)CALL(Card_Kind, card_id);
            if (kind == KIND_MAGIC_THORN && place->value != 0) {
                CALL(Event_Post, EVENT_OF(side, EVENT_SET_VALUE), place_number, 0, 0);
                if (place->face_up && !place->negated && !place->in_use) {
                    CALL(Event_ShowEffect, side, card_id, place_number);
                    CALL(Player_TakeDamage, 1 - side, (uint32_t)place->value * 500);
                    result = 1;
                }
            }
        }
    }
    return result;
}

/* Pays 500 life for each active Chain Energy */
GAME_FN(0x59d040, CDECLCALL, void, Player_PayChainEnergy, (uint32_t player)) {
    int32_t count = CALL(Field_CountActiveBoth, KIND_CHAIN_ENERGY);
    if (count > 0) {
        CALL(Event_Post, EVENT_OF(player, EVENT_SHOW_WORKING), KIND_CHAIN_ENERGY, 1, 0);
        CALL(Player_PayLife, player, (uint32_t)(count * 500));
    }
}

GAME_FN(0x59d090, CDECLCALL, uint32_t, Field_RunOrichalcosShunoros, (void)) {
    uint32_t n;
    for (n = 0; n < 2; n++) {
        uint32_t player = (Duel_Phase & 1) ^ n;
        uint32_t base = ADDR(Place_Card) + (player & 1) * 0xd44;
        int32_t slot;
        for (slot = 0; slot < 5; slot++) {
            uint32_t card_word = GAME_VAR(uint32_t, base + slot * 0x90);
            uint32_t card_id = card_word & 0xfff;
            if ((uint16_t)CALL(Card_Kind, card_id) == 0x464 &&
                (GAME_VAR(uint8_t, base + slot * 0x90 + 6) & 2) != 0 &&
                CALL(Card_IsProhibited, card_id,
                     ((card_word >> 12) & 1) + ((card_word >> 24) & 0x7f) * 2) == 0) {
                uint32_t mask = 0;
                uint32_t c;
                int32_t shift = 0;
                for (c = 0; shift < 0x20; c++, shift += 0x10) {
                    uint32_t b2 = ADDR(Place_Flags) + (c & 1) * 0xd44;
                    int32_t iv;
                    for (iv = 0; iv < 5; iv++, b2 += 0x90) {
                        if ((GAME_VAR(uint32_t, b2 - 6) & 0xfff) != 0 &&
                            (GAME_VAR(uint8_t, b2) & 2) != 0 &&
                            CALL(Place_CountAttached, c, iv, 0x464) == 0) {
                            if (CALL(Field_CountSameName, c, iv) != 0) {
                                mask |= 1u << ((shift + iv) & 31);
                            } else {
                                uint32_t from = (((uint32_t)slot & 0xff) << 8) | (player & 0xff);
                                uint32_t to = (((uint32_t)iv & 0xff) << 8) | (c & 0xff);
                                CALL(Event_AddLink, player, from, to, 8);
                            }
                        }
                    }
                }
                if (mask == 0) return 0;
                uint32_t active = CALL(Field_CountActive, Duel_Phase & 1, 0x464);
                uint32_t turn_player = Duel_Phase & 1;
                uint32_t card;
                CALL(Event_Post, 0x1e, 0x464, 1, 0);
                card = CALL(Card_FromKind, 0x464) & 0xffff;
                CALL(Field_Destroy, (uint32_t)(active == 0) ^ turn_player, card, mask);
                return 1;
            }
        }
    }
    return 0;
}

GAME_FN(0x59d240, CDECLCALL, void, Field_RunForcedRequisition, (uint32_t player)) {
    if (!CALL(Field_CountActive, player, KIND_FORCED_REQUISITION)) return;
    for (int32_t slot = 5; slot <= 10; slot++) {
        Place *place = PLACE_OF(player, slot);
        Card card = place->card;
        uint32_t id = card.id;
        uint32_t kind = CALL(Card_Kind, id);
        if ((uint16_t)kind != KIND_FORCED_REQUISITION) continue;
        if (!place->face_up || place->negated || place->in_use) continue;
        uint32_t event = EVENT_OF(player, EVENT_SET_VALUE);
        if (!place->requisitioned) {
            CALL(Place_ChangeFlag, player, slot, PLACE_FLAG_REQUISITIONED, 1);
            CALL(Event_Post, event, slot, 0, 0);
            uint32_t card_word = place->card.word;
            uint32_t effect_word = (((slot & 0x1f) | (player << 15) | 0x3c20) << 16) | id;
            CALL(Effect_Queue, effect_word, Card_Serial(card_word), player & 0xff);
        } else {
            CALL(Event_Post, event, slot, 1, 1);
        }
    }
}

/* Updates Prohibition's lasting links. */
GAME_FN(0x59d370, CDECLCALL, void, Field_RunProhibition, (uint32_t side, uint32_t place)) {
    Place *target = PLACE_OF(side, place);
    if ((uint16_t)CALL(Card_Kind, target->card.id) != KIND_PROHIBITION)
        return;

    uint32_t intid = CALL(Card_FromKind, KIND_PROHIBITION) & 0xffff;
    uint32_t pair = TABLE_SPOT(side & 0xff, place & 0xff);

    uint32_t named = 0;
    int32_t count = target->link_count;
    for (int32_t i = 0; i < count; i++) {
        if (target->links[i].type == LINK_PROHIBITED) {
            named = target->link_from[i];
            break;
        }
    }

    CALL(Place_PostMarkDrop, side, place, intid, 1u);

    for (uint32_t player = 0; player < 2; player++) {
        for (int32_t k = 0; k < 11; k++) {
            Place *spot = PLACE_OF(player, k);
            if (CALL(Card_SameName, spot->card.id, named) != 0) {
                uint32_t link = ((uint32_t)(uint8_t)Card_Serial(spot->card.word) << 8) | LINK_LASTING_MARK;
                CALL(Event_AddLink, side, intid, pair, link);
            }
        }
    }

    if ((uint16_t)CALL(Card_Kind, named) != KIND_PARASITE_PARACIDE)
        return;

    for (uint32_t player = 0; player < 2; player++) {
        Place *marks = PLACE_OF(player, PLACE_ITSELF);
        volatile uint16_t *mark_count = (volatile uint16_t *)&marks->link_count;
        if (*mark_count == 0)
            continue;
        uint32_t i = 0;
        do {
            Link *link = &marks->links[i];
            if (link->type == LINK_CONTROL_MARK && marks->link_from[i] == named) {
                uint32_t out = ((uint32_t)link->value << 8) | LINK_LASTING_MARK;
                CALL(Event_AddLink, side, intid, pair, out);
            }
            i++;
        } while ((int32_t)i < (int32_t)*mark_count);
    }
}

/* Posts Solemn Wishes' value event for each active copy. */
GAME_FN(0x59d560, CDECLCALL, void, Field_CountSolemnWishes, (uint32_t side)) {
    for (int32_t i = 5; i < 10; i++) {
        Place *spell = PLACE_OF(side, i);
        if ((uint16_t)CALL(Card_Kind, spell->card.id) == KIND_SOLEMN_WISHES) {
            if (spell->face_up && !spell->negated && !spell->in_use) {
                CALL(Event_Post, EVENT_OF(side, EVENT_SET_VALUE), i, 1, 1);
            }
        }
    }
}

/* Posts Solemn Wishes' value event and gains 500 life when it is active. */
GAME_FN(0x59d5f0, CDECLCALL, uint32_t, Field_RunSolemnWishes, (void)) {
    uint32_t result = 0;
    for (uint32_t side = 0; (int32_t)side < 2; side++) {
        uint32_t who = DUEL.phase.player ^ side;
        for (uint32_t i = 5; (int32_t)i < 10; i++) {
            Place *spell = PLACE_OF(who, i);
            uint32_t card = spell->card.id;
            if ((uint16_t)CALL(Card_Kind, card) == KIND_SOLEMN_WISHES && spell->value != 0) {
                CALL(Event_Post, EVENT_OF(who, EVENT_SET_VALUE), i, 0, 0);
                if (spell->face_up && !spell->negated && !spell->in_use) {
                    CALL(Event_ShowEffect, who, card, i);
                    CALL(Player_GainLife, who, 500);
                    result = 1;
                }
            }
        }
    }
    return result;
}

/* Gives every face-up Coffin Seller on the table the given value, shifted into the byte the caller picked */
GAME_FN(0x59d6e0, CDECLCALL, void, Field_CountCoffinSeller, (uint32_t shift_selector, uint32_t value)) {
    for (uint32_t side = 0; side < 2; side++) {
        uint32_t slot = 5;
        uint8_t *place = (uint8_t *)(ADDR(SpellPlace_State) + (side & 1) * 0xd44);
        do {
            uint32_t id = CALL(Card_Kind, FIELD(uint32_t, place, -0x8c) & 0xfff);
            if ((uint16_t)id == KIND_COFFIN_SELLER) {
                uint32_t state = FIELD(uint32_t, place, 0);
                uint32_t flags = FIELD(uint8_t, place, -0x86);
                /* face up, not negated and its effect is not on the chain */
                if (((flags >> 1) & ~(state >> 5) & ~(state >> 1) & 1) != 0) {
                    CALL(Event_Post, EVENT_OF(side, EVENT_SET_VALUE), slot,
                        value << ((shift_selector * 8) & 31), 1);
                }
            }
            slot++;
            place += 0x90;
        } while ((int32_t)slot < 10);
    }
}

GAME_FN(0x59d790, CDECLCALL, uint32_t, Field_RunCoffinSeller, (void)) {
    uint32_t result = 0;
    for (uint32_t loop = 0; loop < 2; loop++) {
        uint32_t side = DUEL.phase.player ^ loop;
        for (uint32_t slot = 5; slot < 10; slot++) {
            Place *place = PLACE_OF(side, slot);
            uint32_t card_id = place->card.id;
            if ((uint16_t)CALL(Card_Kind, card_id) == KIND_COFFIN_SELLER && place->value != 0) {
                CALL(Event_Post, EVENT_OF(side, EVENT_SET_VALUE), slot, 0, 0);
                if (place->face_up && !place->negated && !place->in_use) {
                    uint32_t player = DUEL.phase.player;
                    CALL(Event_ShowEffect, side, card_id, slot);
                    uint32_t amount = (place->value >> (player * 8)) & 0xff;
                    CALL(Player_TakeDamage, player, amount * 300);
                    player ^= 1;
                    amount = (place->value >> (player * 8)) & 0xff;
                    CALL(Player_TakeDamage, player, amount * 300);
                    result = 1;
                }
            }
        }
    }
    return result;
}

GAME_FN(0x59d8f0, CDECLCALL, uint32_t, Field_RunCardOfSafeReturn, (void)) {
    uint32_t result = 0;
    for (uint32_t loop = 0; loop < 2; loop++) {
        uint32_t side = DUEL.phase.player ^ loop;
        for (uint32_t slot = 5; slot < 10; slot++) {
            Place *place = PLACE_OF(side, slot);
            uint32_t card_id = place->card.id;
            if ((uint16_t)CALL(Card_Kind, card_id) == KIND_CARD_OF_SAFE_RETURN && place->value != 0) {
                CALL(Event_Post, EVENT_OF(side, EVENT_SET_VALUE), slot, 0, 0);
                if (place->face_up && !place->negated && !place->in_use) {
                    uint32_t serial = Card_Serial(place->card.word);
                    uint32_t queued = (((slot & 0x1f) | (side << 15) | 0xa20) << 16) | card_id;
                    CALL(Effect_Queue, queued, serial, 0);
                    result = 1;
                }
            }
        }
    }
    return result;
}

GAME_FN(0x59da10, CDECLCALL, void, Field_CountRapidFireMagician, (uint32_t player)) {
    for (uint32_t slot = 0; slot < 5; slot++) {
        Place *place = PLACE_OF(player, slot);
        Card card = place->card;
        if ((uint16_t)CALL(Card_Kind, card.id) == KIND_RAPID_FIRE_MAGICIAN && place->face_up) {
            if (CALL(Card_IsProhibited, card.id, Card_Serial(card.word)) == 0) {
                CALL(Event_Post, EVENT_OF(player, EVENT_SET_VALUE), slot, 1, 1);
            }
        }
    }
}

GAME_FN(0x59dab0, CDECLCALL, uint32_t, Field_RunRapidFireMagician, (void)) {
    uint32_t outer = 0;
    uint32_t result = 0;
    for (;;) {
        uint32_t p = (Duel_Phase & 1) ^ outer;
        uint32_t pi = p & 1;
        uint8_t *base = (uint8_t *)ADDR(Place_State) + pi * 0x351 * 4;
        int32_t slot = 0;
        do {
            uint32_t ebx = FIELD(uint32_t, base, -0x8c) & 0xfff;
            uint32_t esi = FIELD(uint16_t, base, -0x84);
            if ((uint16_t)CALL(Card_Kind, ebx) == 0x59a && esi != 0) {
                uint32_t arg = (p != 0 ? 0x8000u : 0u) | 0x88u;
                CALL(Event_Post, arg, (uint32_t)slot, 0, 0);
                uint32_t v = FIELD(uint32_t, base, 0);
                uint32_t b = FIELD(uint8_t, base, -0x86);
                if ((((b >> 1) & ~(v >> 5) & ~(v >> 1)) & 1) != 0) {
                    CALL(Event_ShowEffect, p, ebx, (uint32_t)slot);
                    outer = 0;
                    if ((int32_t)esi > 0) {
                        outer = esi;
                        do {
                            CALL(Player_TakeDamage, 1 - p, 0x1f4);
                            esi--;
                        } while (esi != 0);
                    }
                    result = 1;
                }
            }
            base += 0x90;
            slot++;
        } while (slot <= 4);
        outer++;
        if (!((int32_t)outer < 2)) break;
    }
    return result;
}
