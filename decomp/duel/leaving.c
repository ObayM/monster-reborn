/* Cards leaving the table and what follows from it */
#include "../cards.h"

/* One place of the table, the way the card code looks at it. It is the same memory as Place */
typedef struct CardSlot {
    uint32_t word;           /* 0x00  Card: low 12 bits the id, bit 12 the owner, 24 to 30 which copy */
    uint8_t  pad04[2];       /* 0x04 */
    uint8_t  flags;          /* 0x06  bit 1: face up */
    uint8_t  pad07[3];       /* 0x07 */
    uint16_t link_count;     /* 0x0a  effects of other cards on this one */
    uint8_t  links[0x80];    /* 0x0c  where the card behind each lies: words at 0x0c, kind bytes at 0x4c, stride 2 */
    uint32_t state;          /* 0x8c  bit 1: its effect is on the chain, bit 5: negated */
} CardSlot;
_Static_assert(offsetof(CardSlot, word) == 0x00, "word");
_Static_assert(offsetof(CardSlot, flags) == 0x06, "flags");
_Static_assert(offsetof(CardSlot, link_count) == 0x0a, "link_count");
_Static_assert(offsetof(CardSlot, links) == 0x0c, "links");
_Static_assert(offsetof(CardSlot, state) == 0x8c, "state");
_Static_assert(sizeof(CardSlot) == 0x90, "size");

static CardSlot *slot_at(uint32_t player, uint32_t place) {
    CardSlot *base = &GAME_VAR(CardSlot, ADDR(Place_Card));
    return (CardSlot *)((uint8_t *)base + (player & 1u) * 0xd44u + place * 0x90u);
}

/* face up, not negated, its effect not already on the chain */
static int slot_is_live(CardSlot *slot) {
    uint32_t flags = slot->flags;
    uint32_t state = slot->state;
    return (int)(((flags >> 1) & ~(state >> 5) & ~(state >> 1)) & 1u);
}

/* also marks what goes together with it, like the letters of Destiny Board */
GAME_FN(0x576360, CDECLCALL, void, Place_MarkLeaving,
        (uint32_t player, uint32_t place, uint32_t indirect, uint32_t cause))
{
    uint32_t self_card = CALL(Card_IdAt, player, place, 0);
    uint16_t cause_type = (uint16_t)CALL(Card_Type, cause);
    if (cause_type == TYPE_SPELL && CALL(Monster_IgnoresSpells, player, place) != 0)
        return;
    if ((uint16_t)self_card == 0)
        return;

    uint32_t player_shifted = player << 4;
    uint32_t leaving_bit = 1u << ((player_shifted + place) & 31u);
    uint32_t leaving = Place_Leaving;
    if (leaving & leaving_bit)
        return;
    Place_Leaving = leaving | leaving_bit;

    uint16_t kind = (uint16_t)CALL(Card_Kind, self_card);

    if (kind > KIND_PREMATURE_BURIAL) {
        /* Destiny Board and its Spirit Messages stand and fall together */
        if (kind == KIND_DESTINY_BOARD || (kind > KIND_CYCLON_LASER && kind <= KIND_SPIRIT_MESSAGE_L)) {
            if ((int32_t)place >= PLACE_SPELL) {
                CardSlot *self = slot_at(player, place);
                if ((self->flags & 2) != 0 &&
                    CALL(Field_CountActive, player, KIND_DESTINY_BOARD) != 0) {
                    for (uint32_t spot = PLACE_SPELL; spot < PLACE_FIELD; spot++) {
                        if (spot == place)
                            continue;
                        CardSlot *other = slot_at(player, spot);
                        if ((other->word & 0xfff) == 0)
                            continue;
                        if ((other->flags & 2) == 0)
                            continue;
                        uint16_t other_kind = (uint16_t)CALL(Card_Kind, other->word & 0xfff);
                        if (!(other_kind == KIND_DESTINY_BOARD ||
                              (other_kind > KIND_CYCLON_LASER && other_kind <= KIND_SPIRIT_MESSAGE_L)))
                            continue;
                        uint32_t board = (uint16_t)CALL(Card_FromKind, KIND_DESTINY_BOARD);
                        CALL(Place_MarkLeaving, player, spot, 1, board);
                    }
                }
            }
        }
    } else if (kind == KIND_PREMATURE_BURIAL) {
        if (indirect != 0) {
            CardSlot *self = slot_at(player, place);
            if (slot_is_live(self)) {
                uint16_t equipped = (uint16_t)CALL(Place_FindEquipped, player, place);
                if (equipped != 0xffff) {
                    uint32_t target_player = equipped & 0xff;
                    uint32_t target_place = (equipped >> 8) & 0xff;
                    CardSlot *target = slot_at(target_player, target_place);
                    if ((target->word & 0xfff) != 0 && (target->flags & 2) != 0)
                        CALL(Place_MarkLeaving, target_player, target_place, 1, self_card & 0xffff);
                }
            }
        }
    } else if (kind == KIND_TOON_WORLD) {
        if (indirect != 0) {
            for (uint32_t side = 0; side < 2; side++) {
                for (uint32_t spot = PLACE_MONSTER; spot < PLACE_SPELL; spot++) {
                    CardSlot *toon = slot_at(side, spot);
                    if ((toon->flags & 2) != 0 &&
                        CALL(Card_IsToon, toon->word & 0xfff) != 0) {
                        uint32_t toon_card = toon->word;
                        uint32_t toon_serial = ((toon_card >> 0xc) & 1) + ((toon_card >> 0x18) & 0x7f) * 2;
                        if (CALL(Card_IsProhibited, toon_card & 0xfff, toon_serial) == 0)
                            CALL(Place_MarkLeaving, side, spot, 1, self_card & 0xffff);
                    }
                }
            }
        }
    } else if (kind == KIND_CALL_OF_THE_HAUNTED) {
        CardSlot *self = slot_at(player, place);
        if (slot_is_live(self)) {
            uint16_t equipped = (uint16_t)CALL(Place_FindEquipped, player, place);
            if (equipped != 0xffff)
                CALL(Place_MarkLeaving, equipped & 0xff, (equipped >> 8) & 0xff, 1, self_card & 0xffff);
        }
    }

    if (place == PLACE_FIELD) {
        CardSlot *field = slot_at(player, PLACE_FIELD);
        if ((field->flags & 2) != 0) {
            uint32_t opponent = (~player) & 1u;
            CardSlot *opponents_field = slot_at(opponent, PLACE_FIELD);
            if ((opponents_field->word & 0xfff) == 0 || (opponents_field->flags & 2) == 0 ||
                (Place_Leaving & (1u << ((0x1a - player_shifted) & 31u))) != 0) {
                /* Umi gone: Tornado Wall goes with it */
                if ((uint16_t)CALL(Card_Kind, self_card) == KIND_UMI) {
                    for (uint32_t side = 0; side < 2; side++) {
                        for (uint32_t spot = PLACE_SPELL; spot <= PLACE_FIELD; spot++) {
                            CardSlot *wall = slot_at(side, spot);
                            if ((uint16_t)CALL(Card_Kind, wall->word & 0xfff) == KIND_TORNADO_WALL &&
                                (wall->flags & 2) != 0 &&
                                (((uint8_t *)wall)[0x8c] & 0x20) == 0) {
                                CALL(Place_MarkLeaving, side, spot, 1, self_card & 0xffff);
                            }
                        }
                    }
                }
            }
        }
    }

    {
        uint32_t side = player & 1u;
        CardSlot *self = slot_at(side, place);
        if (self->link_count != 0) {
            uint8_t *slot_bytes = (uint8_t *)self;
            uint32_t link = 0;
            do {
                uint16_t from = *(uint16_t *)(slot_bytes + 0x0c + 2 * link);
                uint8_t link_flags = slot_bytes[0x4c + 2 * link];
                uint32_t from_player = from & 0xff;
                uint32_t from_place = (from >> 8) & 0xff;
                uint32_t type = link_flags & 0xf;
                if (type == LINK_EQUIP || type == LINK_EQUIP_MARK || type == LINK_ABSORBED) {
                    CardSlot *behind = slot_at(from_player, from_place);
                    if ((behind->word & 0xfff) != 0)
                        CALL(Place_MarkLeaving, from_player, from_place, 1, 0);
                } else if (type == LINK_TARGET || type == LINK_WHILE_OUT || type == 7) {
                    CardSlot *behind = slot_at(from_player, from_place);
                    uint16_t behind_kind = (uint16_t)CALL(Card_Kind, behind->word & 0xfff);
                    if (behind_kind == KIND_SHADOW_SPELL || behind_kind == KIND_MASK_OF_DISPEL) {
                        if ((((uint8_t *)behind)[0x8c] & 0x20) == 0)
                            CALL(Place_MarkLeaving, from_player, from_place, 1, 0);
                    } else if (behind_kind == KIND_SPELLBINDING_CIRCLE || behind_kind == KIND_CALL_OF_THE_HAUNTED) {
                        if ((((uint8_t *)behind)[0x8c] & 0x20) == 0 && indirect != 0)
                            CALL(Place_MarkLeaving, from_player, from_place, 1, 0);
                    }
                }
                link++;
            } while (link < (uint32_t)self->link_count);
        }
    }
}

GAME_FN(0x576940, CDECLCALL, uint32_t, Field_DestroyBy, (uint16_t *card, uint32_t places)) {
    return CALL(Field_SendCards, card, places, KIND_FLAME_SWORDSMAN, 2);
}

/* moves the cards in the places of the mask to the hand, the deck, the graveyard or out of play, returns which ones went */
GAME_FN(0x576960, CDECLCALL, uint32_t, Field_SendCards, (uint16_t *card, uint32_t places, int32_t kind, uint32_t how)) {
    uint32_t leaving_before = Place_Leaving;
    uint32_t mode = (how >> 1) & 1;
    uint32_t mask = CALL(Field_KeepAffected, card, places, mode);
    uint32_t side, slot;
    int32_t bit_index;

    for (side = 0; (int32_t)side < 2; side++) {
        uint32_t player = (Duel_Phase & 1) ^ side;
        bit_index = (int32_t)(player << 4);
        for (slot = 0; (int32_t)slot <= 10; slot++, bit_index++) {
            if (mask & (1u << (bit_index & 31))) {
                CALL(Place_MarkLeaving, player, slot, mode, (uint32_t)*card);
            }
        }
    }

    if (Place_Leaving != 0) {
        CALL(Field_UpdateNegation);
        if (CALL(Field_CountActiveBoth, KIND_DARK_MAGICIAN_OF_CHAOS) != 0) {
            how |= 0x10000;
        }
        CALL(Trigger_Hold);
        Place_Leaving = mask | leaving_before;
        for (side = 0; (int32_t)side < 2; side++) {
            uint32_t player = (Duel_Phase & 1) ^ side;
            int32_t offset = 0;
            bit_index = (int32_t)(player << 4);
            slot = 0;
            for (;;) {
                uint32_t bit = 1u << (bit_index & 31);
                if (mask & bit) {
                    uint32_t card_word = (uint32_t)*(uint16_t *)(ADDR(Place_Card) + offset + (player & 1) * 0xd44) & 0xfff;
                    int32_t is_fusion = (int32_t)CALL(Card_IsFusion, card_word);
                    int32_t destination = kind;
                    uint32_t flags;
                    if (is_fusion != 0 && (kind == KIND_AMAZONESS_PALADIN || kind == KIND_CYBER_DINOSAUR)) {
                        destination = KIND_TYHONE;
                    }
                    Place_Leaving = Place_Leaving & ~bit;
                    flags = card[1];
                    CALL(Place_SendCard, player, slot, destination,
                               (uint32_t)((((flags >> 14) & 1) ^ (flags & 1)) != player) + how,
                               (uint32_t)*card);
                }
                slot++;
                offset += 0x90;
                bit_index++;
                if (offset > 0x5a0) break;
            }
        }
        CALL(Trigger_Release);
    }
    return Place_Leaving ^ leaving_before;
}

/* takes the card of a table place off the table: marks it as leaving, posts where it goes and lets the cards tied to it react */
GAME_FN(0x576b30, CDECLCALL, uint32_t, Place_SendCard,
        (uint32_t player, uint32_t slot, uint32_t dest, uint32_t how, uint32_t kind)) {
    uint32_t side = player & 1u;
    uint32_t card_offset = slot * 0x90u + side * 0xd44u;
    uint8_t *card = (uint8_t *)(ADDR(Place_Card) + card_offset);
    uint32_t card_id = FIELD(uint16_t, card, 0) & 0xfffu;
    uint32_t card_type = CALL(Card_Type, kind);

    if (((uint16_t)card_type == TYPE_SPELL && CALL(Monster_IgnoresSpells, player, slot) != 0u) ||
        (dest != PLACE_GRAVE && dest != PLACE_BANISHED && (FIELD(uint8_t, card, 0x8c) & 4u) != 0u) ||
        card_id == 0u) {
        return 0u;
    }

    uint32_t mask = 1u << (((player << 4) + slot) & 31u);
    if ((Place_Leaving & mask) != 0u) {
        return 0u;
    }

    uint32_t not_face_down = (~how >> 3) & 1u;
    uint32_t how_bit1 = (how >> 1) & 1u;
    uint32_t not_token = 0u;

    /* a token sent to the graveyard vanishes instead, the events say which */
    if (dest == PLACE_GRAVE) {
        uint16_t card_kind = (uint16_t)CALL(Card_Kind, card_id);
        if (card_kind < KIND_INSECT_MONSTER_TOKEN) {
            not_token = 1u;
        } else {
            card_kind = (uint16_t)CALL(Card_Kind, card_id);
            not_token = (card_kind > KIND_SLIME_TOKEN) ? 1u : 0u;
        }
    }

    uint32_t card_val = FIELD(uint32_t, card, 0);
    uint32_t serial = ((((card_val >> 12) & 1u) + (((card_val >> 24) & 0x7fu) * 2u)) & 0xffu);

    if (dest == PLACE_GRAVE && (how & 0x10000u) != 0u) {
        dest = PLACE_BANISHED;
        not_token = 0u;
    }

    /* the card, where it lies and where it goes packed in one number, as the queue and trigger take it */
    uint32_t flags_word = FIELD(uint16_t, card, 6);
    uint32_t packed;
    packed = (not_face_down == 0u) ? 1u : 0u;
    packed = (packed << 4) | (dest & 0xfu);
    packed = (packed << 1) | ((how ^ player) & 1u);
    packed = (packed << 2) | (flags_word & 2u);
    packed = (packed << 1) | how_bit1;
    packed = (packed << 1) | (flags_word & 1u);
    packed = (packed << 4) | (slot & 0xfu);
    packed = (packed << 1) | side;
    packed <<= 8;
    serial = (serial & 0xff8080ffu) | packed;

    Place_Leaving |= mask;

    if ((how & 0x1000u) != 0u) {
        uint32_t number = ((player != 0u) ? 0x8000u : 0u) | EVENT_TRIBUTE;
        uint32_t arg = (not_token == 0u) ? 1u : 0u;
        CALL(Event_Post, number, slot, arg, 0u);
    } else if (how_bit1 != 0u) {
        uint32_t arg = (not_token != 0u) ? 1u : 0x10u;
        uint32_t number = ((player != 0u) ? 0x8000u : 0u) | EVENT_DESTROY;
        CALL(Event_Post, number, slot, arg, how);
    } else if ((int32_t)dest <= PLACE_FIELD) {
        uint32_t player_bit = (player != 0u) ? 0x8000u : 0u;
        uint32_t arg2;
        uint32_t arg3;

        CALL(Event_Post, player_bit | EVENT_CLEAR_LINKS, slot, 1u, 0u);

        uint32_t other_side = ((how & 0x20000u) != 0u) ? 1u : 0u;
        uint32_t player_low = player & 0xffu;
        arg2 = ((slot & 0xffu) << 8) | player_low;
        arg3 = ((dest & 0xffu) << 8) | ((other_side ^ player_low) & 0xffu);
        CALL(Event_Post, player_bit | EVENT_MOVE_TO_PLACE, arg2, arg3, 0u);
    } else {
        uint16_t card_kind = (uint16_t)CALL(Card_Kind, card_id);
        uint32_t is_token = 0u;

        if (card_kind >= KIND_INSECT_MONSTER_TOKEN) {
            card_kind = (uint16_t)CALL(Card_Kind, card_id);
            if (card_kind <= KIND_SLIME_TOKEN) {
                is_token = 1u;
            }
        }

        if (is_token != 0u) {
            uint32_t number = ((player != 0u) ? 0x8000u : 0u) | EVENT_DESTROY;
            CALL(Event_Post, number, slot, 1u, 0u);
        } else {
            uint32_t other_side = ((how & 0x20000u) != 0u) ? 1u : 0u;
            uint32_t owner = (FIELD(uint32_t, card, 0) >> 12) & 1u;
            uint32_t pile_player = other_side ^ owner;
            uint32_t pile = dest - 0xbu;
            uint32_t index = 0u;
            uint32_t code;
            uint32_t code_high;
            uint32_t packed_spot;
            uint32_t arg3;
            uint32_t arg2;

            if (pile <= 4u) {
                if (pile == 0u) {
                    uint32_t pile_side = pile_player & 1u;
                    code = 0x351u * pile_side;
                    index = *(uint8_t *)(ADDR(Player_HandCount) + pile_side * 0xd44u);
                } else if (pile == 2u) {
                    code = pile;
                    index = 0u;
                } else {
                    code = pile;
                    index = 1u;
                }
            } else {
                code = pile;
                index = 0u;
            }

            code_high = code & 0xffff0000u;
            packed_spot = ((index & 0xffu) << 7) | code_high | (dest & 0x7fu);
            arg3 = (packed_spot << 1) | (pile_player & 1u);
            arg2 = (((code_high | (slot & 0x7fu)) << 1) | (arg3 & 0xffff0000u) | (player & 1u));
            CALL(Event_Post, EVENT_MOVE_PLACE_CARD, arg2, arg3, how);
        }
    }

    if (not_token != 0u) {
        uint32_t owner = (FIELD(uint32_t, card, 0) >> 12) & 1u;
        CALL(Field_CountCoffinSeller, owner, 1u);
    }

    if ((int32_t)dest > PLACE_FIELD) {
        uint16_t card_kind;

        CALL(Card_QueueLeftField, serial, card);

        card_kind = (uint16_t)CALL(Card_Kind, card_id);
        if (card_kind < KIND_INSECT_MONSTER_TOKEN) {
            CALL(Trigger_Post, (uint32_t)(Duel_Phase & 1u), 0x1cu, serial);
        } else {
            card_kind = (uint16_t)CALL(Card_Kind, card_id);
            if (card_kind > KIND_SLIME_TOKEN) {
                CALL(Trigger_Post, (uint32_t)(Duel_Phase & 1u), 0x1cu, serial);
            }
        }
    }

    CALL(Place_DestroyDependents, card, player, slot, how);
    return 1u;
}

/* Witch of the Black Forest, Black Pendant and the others that do something when they leave the field */
GAME_FN(0x576f40, CDECLCALL, uint32_t, Card_QueueLeftField, (uint32_t spot, Place *place)) {
    uint32_t card_id = place->card.id;
    uint32_t player = (spot >> 8) & 1;
    uint32_t face_up = (spot >> 14) & 1;
    uint32_t from_place = (spot >> 9) & 0xf;
    uint32_t owner_is_player = (((spot >> 9) ^ spot) >> 8) & 1;
    uint32_t left_field = (~spot >> 22) & 1;
    uint32_t went_to_grave = (spot & 0x3c0000) == 0x380000;
    uint32_t kind, result;

    kind = CALL(Card_Kind, card_id);
    if ((uint16_t)kind >= KIND_INSECT_MONSTER_TOKEN) {
        kind = CALL(Card_Kind, card_id);
        if ((uint16_t)kind <= KIND_SLIME_TOKEN)
            return kind;
    }
    kind = CALL(Card_Kind, card_id) & 0xffff;
    result = kind;

    if ((int32_t)kind > KIND_UFO_TURTLE) goto L_over_ufo_turtle;
    if (kind == KIND_UFO_TURTLE) return result;
    if ((int32_t)kind > KIND_THE_IMMORTAL_OF_THUNDER) goto L_over_immortal;
    if (kind == KIND_THE_IMMORTAL_OF_THUNDER) goto L_flip_mark;
    if ((int32_t)kind > KIND_BLACK_PENDANT) goto L_above_black_pendant;
    if (kind == KIND_BLACK_PENDANT || kind == KIND_SANGAN || kind == KIND_AXE_OF_DESPAIR) goto L_leave_mark;
    return result;

L_above_black_pendant:
    if ((int32_t)kind < KIND_HORN_OF_LIGHT) return result;
    if ((int32_t)kind <= KIND_HORN_OF_THE_UNICORN) goto L_leave_mark;
    if (kind == KIND_MALEVOLENT_NUZZLER) goto L_leave_mark;
    return result;

L_over_immortal:
    if ((int32_t)kind > KIND_SWORD_OF_DEEP_SEATED) {
        result = kind - KIND_WINGED_KURIBOH;
        return result;
    }
    if (kind == KIND_SWORD_OF_DEEP_SEATED || kind == KIND_WINGED_SAGE_FALCOS) goto L_grave_mark;
    result = kind - KIND_WITCH_OF_THE_BLACK_FOREST;
    if (result != 0) return result;
    goto L_leave_mark;

L_over_ufo_turtle:
    if ((int32_t)kind > KIND_CHIMERA_THE_FLYING_MYTHICAL_BEAST) goto L_over_chimera;
    if (kind == KIND_CHIMERA_THE_FLYING_MYTHICAL_BEAST) goto L_chimera;
    result = kind - KIND_GIANT_GERM;
    if (result > 9) return result;
    if (result == 2) goto L_flip_mark;
    return result;

L_over_chimera:
    if ((int32_t)kind > KIND_REVIVAL_JAM) {
        if (kind != KIND_DARK_NECROFEAR) return result;
        goto L_necrofear;
    }
    if (kind == KIND_REVIVAL_JAM) return result;
    result = kind - KIND_BEAST_OF_GILFER;
    if (result == 0) goto L_grave_mark;
    result = result - 0xf;
    if (result != 0) return result;
    goto L_leave_mark;

L_flip_mark:
    if (left_field == 0) return result;
    result = went_to_grave;
    if (result == 0) return 0;
    if (FIELD(uint8_t, place, 7) & 2) return result;
    goto L_queue_mark;

L_grave_mark:
    result = went_to_grave;
    if (result == 0) return 0;
    goto L_queue_mark;

L_leave_mark:
    if (left_field == 0) return result;
    result = went_to_grave;
    if (result == 0) return 0;
    goto L_queue_mark;

L_queue_mark: {
    uint32_t word = place->card.word;
    uint32_t desc = ((word & 0xfffff709u) << 19) | (card_id & 0xffff) | 0x384e0000u;
    uint32_t serial = ((word >> 12) & 1) + ((word >> 24) & 0x7f) * 2;
    return CALL(Effect_Queue, desc, serial, spot);
}

L_chimera: {
    uint32_t word, desc, serial;
    result = face_up;
    if (result == 0) return 0;
    word = place->card.word;
    desc = (player << 31) | card_id | 0x385f0000u;
    serial = ((word >> 12) & 1) + ((word >> 24) & 0x7f) * 2;
    return CALL(Effect_Queue, desc, serial, spot);
}

L_necrofear: {
    uint32_t word, owner, serial, blocked;
    word = place->card.word;
    owner = (word >> 12) & 1;
    result = owner;
    if (player != owner) return result;
    if ((int32_t)from_place >= 5) return result;
    if (face_up == 0) return result;
    if (went_to_grave == 0) return result;
    if (owner_is_player == 0) return result;
    serial = owner + ((word >> 24) & 0x7f) * 2;
    blocked = CALL(Card_IsProhibited, card_id, serial);
    if (blocked != 0) return blocked;
    word = place->card.word;
    owner = (word >> 12) & 1;
    serial = owner + ((word >> 24) & 0x7f) * 2;
    CALL(Event_ShowEffectAt, owner, 0xe, card_id, serial);
    word = place->card.word;
    serial = ((((word >> 24) & 0x7f) << 1) + ((word >> 12) & 1)) & 0xff;
    return CALL_THIS(AT_Player_AddMark, serial, player, card_id, (serial << 8) | LINK_MARK);
}
}

/* PLACE_OF, counted from base */
#define PLACE_AT(player, place) ((Place *)(base + ((player) & 1) * sizeof(Player) + (place) * sizeof(Place)))

/* what was tied to a card that leaves: its equips, Toon monsters, Destiny Board */
GAME_FN(0x577280, CDECLCALL, void, Place_DestroyDependents, (Place *place, uint32_t player, int32_t slot, uint32_t how)) {
    uint8_t *base = (uint8_t *)ADDR(Place_Card);
    uint32_t leaving = place->card.word;
    uint32_t id = leaving & 0xfff;
    uint32_t destroyed = (how >> 1) & 1;   /* the card is destroyed, it doesn't just leave the field */
    how &= 0x10000;
    uint32_t kind = CALL(Card_Kind, id) & 0xffff;

    if (kind > KIND_PREMATURE_BURIAL) {
        /* Destiny Board: its Spirit Message letters go with it */
        if (kind == KIND_DESTINY_BOARD || (kind > KIND_CYCLON_LASER && kind <= KIND_SPIRIT_MESSAGE_L)) {
            if (slot >= 5) {
                if (CALL(Field_CountActive, player, KIND_DESTINY_BOARD) != 0) {
                    for (uint32_t zone = PLACE_SPELL; zone < PLACE_FIELD; zone++) {
                        if (zone != (uint32_t)slot) {
                            Place *message = PLACE_AT(player, zone);
                            uint32_t word = message->card.word;
                            if ((word & 0xfff) != 0 && message->face_up) {
                                uint32_t message_kind = CALL(Card_Kind, FIELD(uint16_t, message, 0) & 0xfff) & 0xffff;
                                if (message_kind == KIND_DESTINY_BOARD ||
                                    (message_kind > KIND_CYCLON_LASER && message_kind <= KIND_SPIRIT_MESSAGE_L)) {
                                    uint32_t board = CALL(Card_FromKind, KIND_DESTINY_BOARD) & 0xffff;
                                    CALL(Place_SendCard, player, zone, PLACE_GRAVE, how + 2, board);
                                }
                            }
                        }
                    }
                }
            }
        }
        goto done;
    }

    if (kind == KIND_PREMATURE_BURIAL) {
        if (destroyed == 0) goto done;
    } else if (kind == KIND_TOON_WORLD) {
        if (destroyed != 0) {
            /* every face-up Toon monster on the table goes with Toon World */
            for (uint32_t side = 0; side < 2; side++) {
                for (uint32_t zone = 0; zone < 5; zone++) {
                    Place *toon = PLACE_AT(side, zone);
                    if (toon->face_up && CALL(Card_IsToon, FIELD(uint16_t, toon, 0) & 0xfff) != 0) {
                        uint32_t word = toon->card.word;
                        if (CALL(Card_IsProhibited, word & 0xfff, ((word >> 12) & 1) + ((word >> 24) & 0x7f) * 2) == 0)
                            CALL(Place_SendCard, side, zone, PLACE_GRAVE, (side != player ? 1 : 0) + 2 + how, id);
                    }
                }
            }
        }
        goto done;
    } else if (kind != KIND_CALL_OF_THE_HAUNTED) {
        goto done;
    }

    /* Premature Burial or Call of the Haunted: the monster it brought back goes with it */
    {
        Place *self = PLACE_AT(player, (uint32_t)slot);
        uint32_t word = self->card.word;
        if ((word & 0xfff) == id) {
            uint32_t state = self->state;
            uint32_t flags = *(uint8_t *)&self->flags;
            if ((flags >> 1) & ~(state >> 5) & ~(state >> 1) & 1) {
                uint32_t found = CALL(Place_FindEquipped, player, slot);
                if ((found & 0xffff) != 0xffff) {
                    uint32_t equip_player = found & 0xff;
                    uint32_t equip_slot = (found >> 8) & 0xff;
                    Place *equip = PLACE_AT(equip_player, equip_slot);
                    if (equip->card.id != 0 && equip->face_up) {
                        CALL(Place_SendCard, equip_player, equip_slot, PLACE_GRAVE,
                             (equip_player != player ? 1 : 0) + 2 + how, id);
                    }
                }
            }
        }
    }

done:
    if (slot == PLACE_FIELD) {
        /* a face-up field card: the terrain goes back to none, and Tornado Wall needs Umi */
        Place *field = PLACE_AT(player, PLACE_FIELD);
        if (field->face_up) {
            uint32_t other = (-1u - player) & 1;
            Place *other_field = PLACE_AT(other, PLACE_FIELD);
            int terrain_goes;
            if (other_field->card.id == 0 || !other_field->face_up) {
                terrain_goes = 1;
            } else {
                uint32_t bit = 1u << ((0x1a - (player << 4)) & 31);    /* the other player's field bit in Place_Leaving */
                terrain_goes = (Place_Leaving & bit) != 0;
            }
            if (terrain_goes) {
                CALL(Event_Post, (player != 0 ? 0x8000 : 0) | EVENT_SET_TERRAIN, 0, 0, 0);
                if ((CALL(Card_Kind, id) & 0xffff) == KIND_UMI) {
                    for (uint32_t side = 0; side < 2; side++) {
                        for (uint32_t zone = PLACE_SPELL; zone <= PLACE_FIELD; zone++) {
                            Place *wall = PLACE_AT(side, zone);
                            if ((CALL(Card_Kind, FIELD(uint16_t, wall, 0) & 0xfff) & 0xffff) == KIND_TORNADO_WALL &&
                                wall->face_up && !wall->negated) {
                                uint32_t wall_id = CALL(Card_FromKind, KIND_TORNADO_WALL) & 0xffff;
                                CALL(Place_SendCard, side, zone, PLACE_GRAVE, (side != player ? 1 : 0) + 2 + how, wall_id);
                            }
                        }
                    }
                }
            }
        }
    }

    /* the cards this one was tied to on the table */
    if (place->link_count == 0)
        return;
    for (int32_t i = 0;;) {
        uint32_t type = place->links[i].kind & 0xf;
        uint16_t from = place->link_from[i];
        uint32_t from_player = from & 0xff;
        uint32_t from_place = (from >> 8) & 0xff;
        int send = 0;

        if (type == LINK_EQUIP || type == LINK_EQUIP_MARK || type == LINK_ABSORBED) {
            Place *tied = PLACE_AT(from_player, from_place);
            if (tied->card.id != 0)
                send = 1;
        } else if (type == LINK_TARGET || type == LINK_WHILE_OUT || type == 7 || type == LINK_FIELD) {
            Place *tied = PLACE_AT(from_player, from_place);
            uint32_t tied_kind = CALL(Card_Kind, FIELD(uint16_t, tied, 0) & 0xfff) & 0xffff;
            if (tied_kind > KIND_SHADOW_SPELL) {
                if (tied_kind == KIND_MASK_OF_DISPEL && !tied->negated)
                    send = 1;
            } else if (tied_kind == KIND_SHADOW_SPELL) {
                if (!tied->negated)
                    send = 1;
            } else if (tied_kind == KIND_SPELLBINDING_CIRCLE || tied_kind == KIND_CALL_OF_THE_HAUNTED) {
                if (!tied->negated && destroyed != 0)
                    send = 1;
            }
        }

        if (send)
            CALL(Place_SendCard, from_player, from_place, PLACE_GRAVE, how + 2, 0);
        if (!(++i < (int32_t)place->link_count))
            break;
    }
}

/* the cards in the places of the mask (16 bits per player), destroyed by this player's card */
GAME_FN(0x5777f0, CDECLCALL, uint32_t, Field_Destroy, (uint32_t player, uint32_t card, uint32_t mask)) {
    volatile Effect effect;
    FIELD(uint32_t, &effect, 4) = 0;    /* flags and the first target */
    effect.id = (uint16_t)card;
    effect.from = (uint16_t)(player & 1u);
    FIELD(uint32_t, &effect, 8) = 0;    /* the next two targets */
    FIELD(uint32_t, &effect, 0xc) = 0;  /* the last two targets */
    effect.value = 0;
    return CALL(Field_SendCards, (uint32_t)(uintptr_t)&effect, mask, PLACE_GRAVE, 2);
}

/* destroys one place's card through Field_Destroy and tells whether it went */
GAME_FN(0x577840, CDECLCALL, uint32_t, Place_Destroy, (uint32_t player, uint32_t place, uint32_t destroyer, uint32_t card)) {
    uint32_t mask = 1u << (((player << 4) + place) & 31u);
    uint32_t sent = CALL(Field_Destroy, player ^ destroyer, card, mask);
    return (sent & mask) ? 1u : 0u;
}

/* destroys one place's card by the card of the given effect and tells whether it went */
GAME_FN(0x577880, CDECLCALL, uint32_t, Place_DestroyBy, (Effect *effect, uint32_t player, uint32_t place)) {
    uint32_t mask = 1u << (((player << 4) + place) & 31u);
    uint32_t sent = CALL(Field_DestroyBy, effect, mask);
    return (sent & mask) != 0 ? 1u : 0u;
}

/* destroys a negated card in one place and tells whether it went to the graveyard */
GAME_FN(0x5778b0, CDECLCALL, uint32_t, Place_DestroyNegated, (Effect *effect, uint32_t player, uint32_t place)) {
    uint32_t mask = 1u << (((player << 4) + place) & 31u);
    uint32_t sent = CALL(Field_SendCards, effect, mask, PLACE_GRAVE, 0xa);
    return (sent & mask) != 0 ? 1u : 0u;
}

/* banishes the card in one place and tells whether it went */
GAME_FN(0x5778f0, CDECLCALL, uint32_t, Place_Banish, (uint32_t player, uint32_t place, uint32_t kind)) {
    uint32_t mask = 1u << (((player << 4) + place) & 31u);
    Effect effect;
    effect.from = (uint16_t)(player & 1u);
    FIELD(uint32_t, &effect, 4) = 0;
    FIELD(uint32_t, &effect, 8) = 0;
    FIELD(uint32_t, &effect, 0xc) = 0;
    effect.id = 0;
    effect.value = 0;
    uint32_t sent = CALL(Field_SendCards, (uint32_t)(uintptr_t)&effect, mask, PLACE_BANISHED, kind);
    return (sent & mask) != 0;
}

/* banishes one place's card by the card of the given effect and tells whether it went */
GAME_FN(0x577950, CDECLCALL, uint32_t, Place_BanishBy, (Effect *effect, uint32_t player, uint32_t place, uint32_t kind)) {
    uint32_t mask = 1u << (((player << 4) + place) & 31u);
    uint32_t sent = CALL(Field_SendCards, effect, mask, PLACE_BANISHED, kind);
    return (sent & mask) != 0;
}

/* takes one place's card back to the hand and tells whether it went */
GAME_FN(0x577990, CDECLCALL, uint32_t, Place_ReturnToHandBy, (Effect *effect, uint32_t player, uint32_t place)) {
    uint32_t mask = 1u << (((player << 4) + place) & 31u);
    uint32_t sent = CALL(Field_SendCards, effect, mask, PLACE_HAND, 0);
    return (sent & mask) != 0 ? 1u : 0u;
}

/* takes one place's card of the given card back to the hand and tells whether it went */
GAME_FN(0x5779d0, CDECLCALL, uint32_t, Place_ReturnToHand, (uint32_t player, uint32_t place, uint32_t other, uint32_t card)) {
    Effect effect;
    FIELD(uint32_t, &effect, 4) = 0;
    FIELD(uint32_t, &effect, 8) = 0;
    uint32_t mask = 1u << (((player << 4) + place) & 31u);
    FIELD(uint32_t, &effect, 0xc) = 0;
    effect.id = (uint16_t)card;
    effect.from = (uint16_t)(((uint32_t)(uint8_t)other ^ (uint32_t)(uint8_t)player) & 1u);
    effect.value = 0;
    uint32_t sent = CALL(Field_SendCards, (uint32_t)(uintptr_t)&effect, mask, PLACE_HAND, 0);
    return (sent & mask) != 0 ? 1u : 0u;
}

/* takes the cards of the mask back to the hand */
GAME_FN(0x577a40, CDECLCALL, uint32_t, Field_ReturnToHandBy, (Effect *effect, uint32_t mask)) {
    return CALL(Field_SendCards, effect, mask, PLACE_HAND, 0);
}

/* puts one place's card back on the deck and tells whether it went */
GAME_FN(0x577a60, CDECLCALL, uint32_t, Place_ReturnToDeckBy, (Effect *effect, uint32_t player, uint32_t place)) {
    uint32_t mask = 1u << (((player << 4) + place) & 31u);
    uint32_t sent = CALL(Field_SendCards, effect, mask, PLACE_DECK, 0);
    return (sent & mask) != 0;
}

GAME_FN(0x577aa0, CDECLCALL, uint32_t, Field_ReturnToDeckBy, (uint16_t *effect, uint32_t mask)) {
    return CALL(Field_SendCards, effect, mask, PLACE_DECK, 0);
}

/* into the deck of the player who doesn't have it now */
GAME_FN(0x577ac0, CDECLCALL, uint32_t, Place_SendToOtherDeckBy, (uint16_t *card, uint32_t player, uint32_t place)) {
    uint32_t owner = PLACE_OF(player, place)->card.owner;
    uint32_t bit = 1u << ((player * 16 + place) & 31);
    return (CALL(Field_SendCards, card, bit, PLACE_DECK, owner == player ? 0x20000 : 0) & bit) != 0;
}

/* the Effect-shaped argument Field_SendCards takes, built on the stack */
typedef struct SendArgs {
    uint16_t id;        /* 0x00 */
    uint16_t from;      /* 0x02  Effect: who sends, in the lowest bit */
    uint32_t zeros[3];  /* 0x04  Effect.flags and Effect.targets, all zero here */
    uint32_t value;     /* 0x10 */
} SendArgs;

GAME_FN(0x577b30, CDECLCALL, uint32_t, Place_Tribute, (uint32_t player, uint32_t place)) {
    SendArgs args;
    args.from = (uint16_t)(player & 1);
    uint32_t bit = 1u << ((player * 16 + place) & 31);
    args.zeros[0] = 0;
    args.zeros[1] = 0;
    args.zeros[2] = 0;
    args.id = 0;
    args.value = 0;
    return (CALL(Field_SendCards, &args, bit, PLACE_GRAVE, 0x1000) & bit) != 0;
}

/* a fusion material goes to the graveyard */
GAME_FN(0x577b90, CDECLCALL, uint32_t, Place_UseAsMaterial, (uint32_t player, uint32_t place)) {
    SendArgs args;
    args.from = (uint16_t)(player & 1);
    uint32_t bit = 1u << ((player * 16 + place) & 31);
    args.id = 0;
    args.zeros[0] = 0;
    args.zeros[1] = 0;
    args.zeros[2] = 0;
    args.value = 0;
    return (CALL(Field_SendCards, &args, bit, PLACE_GRAVE, 0x20) & bit) != 0;
}

GAME_FN(0x577bf0, CDECLCALL, uint32_t, Place_SendToGrave, (uint32_t player, uint32_t place, uint32_t by_other, uint32_t card_id)) {
    SendArgs args;
    uint32_t bit = 1u << ((player * 16 + place) & 31);
    args.zeros[0] = 0;
    args.zeros[1] = 0;
    args.zeros[2] = 0;
    args.id = (uint16_t)card_id;
    args.from = (uint16_t)((by_other ^ player) & 1);
    args.value = 0;
    return (CALL(Field_SendCards, &args, bit, PLACE_GRAVE, 0) & bit) != 0;
}

GAME_FN(0x577c60, CDECLCALL, uint32_t, Place_SendToGraveBy, (uint16_t *effect, uint32_t player, uint32_t place)) {
    uint32_t bit = 1u << ((player * 16 + place) & 31);
    return (CALL(Field_SendCards, effect, bit, PLACE_GRAVE, 0) & bit) != 0;
}

/* sends the card in a place wherever asked, flagged when it changes hands */
GAME_FN(0x577ca0, CDECLCALL, uint32_t, Place_SendBy,
        (uint16_t *card, uint32_t player, uint32_t place, uint32_t from, uint32_t destination))
{
    uint32_t bit = 1u << ((player * 16 + place) & 31);
    return (CALL(Field_SendCards, card, bit, destination, player != from ? 0x20000 : 0) & bit) != 0;
}

/* a monster beaten in battle is taken off the table, and the effects that answer to that are queued */
GAME_FN(0x577cf0, CDECLCALL, uint32_t, Monster_DestroyInBattle, (uint32_t player, int32_t place, Place *card_place, int32_t was_attacked, uint32_t cause)) {
    uint32_t word = card_place->card.word;
    if ((word & 0xfff) == 0) return word;
    if (place >= PLACE_SPELL) return word;

    uint32_t kind = (uint16_t)CALL(Card_Kind, word & 0xfff);
    if (kind >= KIND_INSECT_MONSTER_TOKEN) {
        kind = (uint16_t)CALL(Card_Kind, card_place->card.id);
        if (kind <= KIND_SLIME_TOKEN) {
            CALL(Event_Post, EVENT_OF(player, EVENT_DESTROY_IN_BATTLE), (uint32_t)place, 0, (uint32_t)(was_attacked != 0));
            goto done;
        }
    }

    if (CALL(Field_CountActiveBoth, KIND_DARK_MAGICIAN_OF_CHAOS) != 0) {
        CALL(Event_Post, EVENT_OF(player, EVENT_DESTROY_IN_BATTLE), (uint32_t)place, 1, (uint32_t)(was_attacked != 0));
        goto done;
    }

    CALL(Event_Post, EVENT_OF(player, EVENT_DESTROY_IN_BATTLE), (uint32_t)place, 0, (uint32_t)(was_attacked != 0));
    CALL(Field_CountCoffinSeller, card_place->card.owner, 1);
    kind = (uint16_t)CALL(Card_Kind, card_place->card.id);

    if (kind > KIND_GIANT_RAT) goto beyond_rat;
    if (kind == KIND_GIANT_RAT) goto queue_effect;
    if (kind > KIND_THE_IMMORTAL_OF_THUNDER) goto beyond_immortal;
    if (kind == KIND_THE_IMMORTAL_OF_THUNDER) goto check_ready;
    if (kind > KIND_BLACK_PENDANT) goto beyond_pendant;
    if (kind == KIND_BLACK_PENDANT) goto queue_effect;
    if (kind == KIND_SANGAN) goto queue_effect;
    if (kind == KIND_AXE_OF_DESPAIR) goto queue_effect;
    goto done;

beyond_pendant:
    if (kind < KIND_HORN_OF_LIGHT) goto done;
    if (kind <= KIND_HORN_OF_THE_UNICORN) goto queue_effect;
    if (kind == KIND_MALEVOLENT_NUZZLER) goto queue_effect;
    goto done;

beyond_immortal:
    if (kind > KIND_SWORD_OF_DEEP_SEATED) goto beyond_sword;
    if (kind == KIND_SWORD_OF_DEEP_SEATED) goto queue_effect;
    if (kind == KIND_WINGED_SAGE_FALCOS) goto queue_effect;
    if (kind == 0x23d) goto queue_effect;
    goto done;

beyond_sword:
    if (kind == KIND_WINGED_KURIBOH) goto queue_effect;
    goto done;

beyond_rat:
    if (kind > KIND_MYSTIC_TOMATO) goto beyond_tomato;
    if (kind == KIND_MYSTIC_TOMATO) goto queue_effect;
    if (kind - KIND_UFO_TURTLE > 0xa) goto done;
    switch (kind) {
    case KIND_UFO_TURTLE: case KIND_GIANT_GERM: case KIND_NIMBLE_MOMONGA:
    case KIND_SHINING_ANGEL: case KIND_MOTHER_GRIZZLY: case KIND_FLYING_KAMAKIRI_1:
        goto queue_effect;
    case KIND_SPEAR_CRETIN:
        goto check_ready;
    default:
        goto done;
    }

beyond_tomato:
    if (kind > KIND_REVIVAL_JAM) goto necrofear;
    if (kind == KIND_REVIVAL_JAM) goto queue_effect;
    if (kind == KIND_BEAST_OF_GILFER) goto queue_effect;
    if (kind == 0x4e9) goto queue_effect;
    goto done;

necrofear:
    if (kind != KIND_DARK_NECROFEAR) goto done;
    word = card_place->card.word;
    uint32_t owner_bit = (word >> 12) & 1;
    if (player != owner_bit) goto done;
    if (was_attacked == 0) goto done;
    uint32_t serial = owner_bit + ((word >> 24) & 0x7f) * 2;
    if (CALL(Card_IsProhibited, word & 0xfff, serial) != 0) goto done;
    word = card_place->card.word;
    serial = ((word >> 12) & 1) + ((word >> 24) & 0x7f) * 2;
    CALL(Event_ShowEffectAt, player, 0xe, word & 0xfff, serial);
    word = card_place->card.word;
    uint32_t mark = (((word >> 24) & 0x7f) * 2 + ((word >> 12) & 1)) & 0xff;
    CALL(Player_AddMark, player, word & 0xfff, (mark << 8) | LINK_MARK);
    goto done;

check_ready:
    if (FIELD(uint8_t, card_place, 7) & 2) goto done;
    goto queue_effect;

queue_effect:
    word = card_place->card.word;
    CALL(Effect_Queue, ((word & 0xfffff549) << 19) | (word & 0xfff) | 0x2a4e0000,
         ((word >> 12) & 1) + ((word >> 24) & 0x7f) * 2, cause);
    goto done;

done:
    word = card_place->card.word;
    if ((uint16_t)CALL(Card_Kind, word & 0xfff) == KIND_CHIMERA_THE_FLYING_MYTHICAL_BEAST) {
        word = card_place->card.word;
        CALL(Effect_Queue, (word & 0xfff) | (player << 31) | 0x2a5f0000,
             ((word >> 12) & 1) + ((word >> 24) & 0x7f) * 2, cause);
    }
    CALL(Trigger_Post, Duel_Phase & 1, 0x15, cause);
    return CALL(Place_DestroyDependents, card_place, player, (uint32_t)place, (uint32_t)(was_attacked != 0) + 6);
}

GAME_FN(0x578030, CDECLCALL, uint32_t, Fighter_DestroyBy, (void *card, int32_t idx)) {
    uint32_t g, side, u7, base, cardid, pos, bFlag, dword, u9, word6, state, t, u11, p1, p2, p3, b, d2;
    int32_t r;
    int doSound;
    uint16_t x, y, z, z2;

    g = Battle_State;
    if (idx == 0) {
        g &= 0xffff;
        side = g & 1;
        u7 = (g >> 8) & 7;
    } else {
        g &= 0xffff;
        side = (g >> 1) & 1;
        u7 = (g >> 11) & 7;
    }

    base = ADDR(Battle_AttackerCard) + (uint32_t)idx * 0x90u;
    cardid = (*(uint16_t *)base) & 0xfff;

    if ((uint16_t)CALL(Card_Type, (uint32_t)*(uint16_t *)card) == 0x16) {
        if (CALL(Monster_IgnoresSpells, side, u7) != 0)
            return 0;
    }
    if (cardid == 0)
        return 0;

    r = (int32_t)CALL(Field_CountActiveBoth, 0x453);
    pos = (r > 0) ? 1u : 0u;

    if (pos != 0) {
        bFlag = 0;
    } else {
        x = (uint16_t)CALL(Card_Kind, cardid);
        if (x < 0x780) {
            bFlag = 1;
        } else {
            y = (uint16_t)CALL(Card_Kind, cardid);
            bFlag = (y > 0x783) ? 1u : 0u;
        }
    }

    dword = *(uint32_t *)base;
    u9 = ((((*(uint8_t *)card >> 0) /* placeholder */, 0)));
    u9 = (((*(uint8_t *)((uint8_t *)card + 2)) & 1) != side) ? 1u : 0u;
    word6 = *(uint16_t *)(base + 6);

    state = (u9 != 0) ? 3u : 2u;

    t = (0xfu - bFlag) & 0xf;
    t = (t << 1) | ((u9 ^ side) & 1);
    t = (t << 2) | (word6 & 2);
    t = (t << 2) | (word6 & 1);
    t |= 2;
    t = (t << 4) | (u7 & 0xf);
    t = (t << 1) | (side & 1);
    t = (t << 8) | ((((dword >> 12) & 1) + ((dword >> 24) & 0x7f) * 2) & 0xff);
    u11 = t;

    p1 = (side != 0) ? 0x8079u : 0x79u;
    p2 = (u7 << 8) | 0xffu;
    p3 = (pos != 0) ? 0x10u : 1u;
    CALL(Event_Post, p1, p2, p3, state);

    if (bFlag != 0) {
        d2 = *(uint32_t *)base;
        CALL(Field_CountCoffinSeller, (d2 >> 12) & 1, 1);
    }

    CALL(Card_QueueLeftField, u11, base);

    doSound = 0;
    z = (uint16_t)CALL(Card_Kind, cardid);
    if (z < 0x780) {
        doSound = 1;
    } else {
        z2 = (uint16_t)CALL(Card_Kind, cardid);
        doSound = (z2 > 0x783) ? 1 : 0;
    }
    if (doSound) {
        b = Duel_Phase & 1;
        CALL(Trigger_Post, b, 0x1c, u11);
    }

    CALL(Place_DestroyDependents, base, side, u7, state);
    return 1;
}

GAME_FN(0x578250, CDECLCALL, uint32_t, Fighter_BanishBy, (uint8_t *card, uint32_t second, uint32_t how))
{
    uint32_t chosen = GAME_VAR(uint16_t, ADDR(Battle_State)), player = second ? chosen >> 1 & 1 : chosen & 1, i = (second ? chosen >> 11 : chosen >> 8) & 7;
    uint32_t *there = (uint32_t *)(ADDR(Battle_AttackerCard) + second * 0x90), id = *there & 0xfff;
    if (TYPE(EFFECT_ID(card)) == 0x16 && CALL(Monster_IgnoresSpells, player, i) || !id) return 0;
    if (KIND(id) >= 0x780 && KIND(id) <= 0x783) send_message(player ? 0x8079 : 0x79, i << 8 | 0xff, 1, 0);
    else {
        uint32_t owner = *there >> 12 & 1;
        if (OWNER(card) != player) how |= 1;
        send_message(0x8f, ((i & 0x7f) | 0xff80) << 1 | player, owner | 0x11e, how);
    }
    CALL(Place_DestroyDependents, there, player, i, how);
    return 1;
}
