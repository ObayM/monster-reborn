/* Searching and counting cards and free places on the table */
#include "../types/battle.h"

/* 1 to 14, which terrain a field spell makes */
GAME_FN(0x569660, CDECLCALL, uint32_t, Terrain_FromKind, (uint32_t id)) {
    uint32_t kind = id & 0xffff;
    if (kind <= 0x42d) {
        if (kind == 0x42d) {
            return 7;
        }
        kind -= 0x149;
        if (kind <= 5) {
            return kind + 1;
        }
        return kind & 0xffff0000;
    }
    if (kind <= 0x60b) {
        if (kind == 0x60b) {
            return 0xe;
        }
        kind -= 0x465;
        if (kind <= 5) {
            return kind + 8;
        }
        return kind & 0xffff0000;
    }
    return 0;
}

/* the first spell place, 5 to 10, where this player has a face up card of the kind */
GAME_FN(0x569720, CDECLCALL, int32_t, Field_FindFaceUpSpell, (uint32_t player, uint32_t kind)) {
    for (uint32_t place = PLACE_SPELL; place <= PLACE_FIELD; place++) {
        Place *spot = PLACE_OF(player, place);
        uint16_t id = spot->card.id;
        if (id != 0 && spot->face_up && (uint16_t)CALL(Card_Kind, id) == (uint16_t)kind) {
            return (int32_t)place;
        }
    }
    return -1;
}

/* whether this very card lies there face up and nothing stops its effect */
GAME_FN(0x569790, CDECLCALL, uint32_t, Place_HasActive, (uint32_t player, uint32_t place, uint32_t id)) {
    uint32_t card_addr = ADDR(Place_Card) + (player & 1) * 0xd44 + place * 0x90;
    uint32_t kind = CALL(Card_Kind, (uint32_t)(GAME_VAR(uint16_t, card_addr) & 0xfff));
    if ((kind & 0xffff) == id
        && (GAME_VAR(uint8_t, card_addr + 6) & 2) != 0
        && (GAME_VAR(uint8_t, card_addr + 0x8c) & 0x22) == 0) {
        uint32_t card = GAME_VAR(uint32_t, card_addr);
        uint32_t prohibited = CALL(Card_IsProhibited, card & 0xfff, ((card >> 12) & 1) + ((card >> 24) & 0x7f) * 2);
        if (prohibited == 0) {
            return 1;
        }
    }
    return 0;
}

GAME_FN(0x569820, CDECLCALL, int32_t, Field_CountActiveExcept, (uint32_t player, uint32_t cardKey, int32_t skip)) {
    int32_t count = 0;
    int32_t i;
    uint32_t a = player & 1;
    uint32_t id = CALL(Card_FromKind, cardKey);
    uint16_t kind = (uint16_t)CALL(Card_Type, id);
    uint8_t *p;

    if (kind < 0x15) {
        p = (uint8_t *)(ADDR(Place_Card) + a * 0xd44);
        for (i = 0; i < 5; i++, p += 0x90) {
            uint32_t v = *(uint32_t *)p;
            uint32_t cid = v & 0xfff;
            if (cid != 0 && i != skip) {
                uint16_t r = (uint16_t)CALL(Card_Kind, cid);
                if (r == (uint16_t)cardKey) {
                    uint32_t d = *(uint32_t *)(p + 0x8c);
                    uint32_t b = p[6];
                    if ((((b >> 1) & ~(d >> 5) & ~(d >> 1)) & 1) != 0) {
                        uint32_t mask = Place_Leaving;
                        if (((1u << (((player << 4) + (uint32_t)i) & 31)) & mask) == 0) {
                            uint32_t w = *(uint32_t *)p;
                            uint32_t arg = ((w >> 12) & 1) + ((w >> 24) & 0x7f) * 2;
                            if (CALL(Card_IsProhibited, cid, arg) == 0)
                                count++;
                        }
                    }
                }
            }
        }
        return count;
    }

    p = (uint8_t *)(ADDR(SpellPlace_Card) + a * 0xd44);
    for (i = 5; i <= 10; i++, p += 0x90) {
        uint32_t v = *(uint32_t *)p;
        uint32_t cid = v & 0xfff;
        if (cid != 0 && i != skip) {
            uint16_t r = (uint16_t)CALL(Card_Kind, cid);
            if (r == (uint16_t)cardKey) {
                uint32_t d = *(uint32_t *)(p + 0x8c);
                uint32_t b = p[6];
                if ((((b >> 1) & ~(d >> 5) & ~(d >> 1)) & 1) != 0) {
                    uint32_t w = *(uint32_t *)p;
                    uint32_t arg = ((w >> 12) & 1) + ((w >> 24) & 0x7f) * 2;
                    if (CALL(Card_IsProhibited, cid, arg) == 0)
                        count++;
                }
            }
        }
    }
    return count;
}

/* face-up cards of this kind whose effect works */
GAME_FN(0x5699a0, CDECLCALL, uint32_t, Field_CountActive, (uint32_t player, uint32_t cardKey))
{
    return CALL(Field_CountActiveExcept, player, cardKey, 0xffffffff);
}

GAME_FN(0x5699c0, CDECLCALL, int32_t, Field_CountActiveBoth, (uint32_t cardKey))
{
    int32_t count1 = (int32_t)CALL(Field_CountActiveExcept, 1, cardKey, 0xffffffff);
    int32_t count0 = (int32_t)CALL(Field_CountActiveExcept, 0, cardKey, 0xffffffff);
    return count0 + count1;
}

/* counts how many face up copies of one card kind the player has on the table, leaving out one place */
GAME_FN(0x5699f0, CDECLCALL, int32_t, Field_CountFaceUpExcept, (uint32_t player, uint32_t kind, int32_t skip)) {
    int32_t count = 0;
    int32_t place;
    uint32_t cardId = CALL(Card_FromKind, kind);
    uint16_t type = (uint16_t)CALL(Card_Type, cardId);

    if (type < TYPE_TRAP) {
        /* the flags byte of each monster place, its card word lies 6 bytes below */
        uint8_t *flags = (uint8_t *)(ADDR(Place_Flags) + (player & 1) * 0xd44);
        for (place = 0; place < PLACE_SPELL; place++) {
            uint32_t id = FIELD(uint32_t, flags, -6) & 0xfff;
            if (id != 0 && place != skip) {
                uint16_t spotKind = (uint16_t)CALL(Card_Kind, id);
                if (spotKind == (uint16_t)kind && (*flags & 2) != 0) {
                    count++;
                }
            }
            flags += 0x90;
        }
        return count;
    }
    {
        /* the flags byte of each spell and field place */
        uint8_t *flags = (uint8_t *)(ADDR(SpellPlace_Flags) + (player & 1) * 0xd44);
        for (place = PLACE_SPELL; place <= PLACE_FIELD; place++) {
            uint32_t id = FIELD(uint32_t, flags, -6) & 0xfff;
            if (id != 0 && place != skip) {
                uint16_t spotKind = (uint16_t)CALL(Card_Kind, id);
                /* bit 1 of the state 0x80 bytes ahead: the card's effect is not on the chain */
                if (spotKind == (uint16_t)kind && (*flags & 2) != 0 && (flags[0x86] & 2) == 0) {
                    count++;
                }
            }
            flags += 0x90;
        }
    }
    return count;
}

GAME_FN(0x569ae0, CDECLCALL, int32_t, Field_CountFaceUp, (uint32_t player, uint32_t cardId))
{
    return (int32_t)CALL(Field_CountFaceUpExcept, player, cardId, -1);
}

GAME_FN(0x569b00, CDECLCALL, int32_t, Field_CountFaceUpBoth, (uint32_t cardId))
{
    int32_t count1 = (int32_t)CALL(Field_CountFaceUpExcept, 1, cardId, 0xffffffff);
    int32_t count0 = (int32_t)CALL(Field_CountFaceUpExcept, 0, cardId, 0xffffffff);
    return count0 + count1;
}

/* active cards of this kind that have counted fewer than limit turns */
GAME_FN(0x569b30, CDECLCALL, int32_t, Field_CountActiveBelow, (uint32_t player, int32_t id, int32_t limit)) {
    int32_t count = 0;
    uint8_t *place = (uint8_t *)(ADDR(SpellPlace_Card) + (player & 1) * 0xd44);
    for (int i = 6; i != 0; i--, place += 0x90) {
        uint32_t word = *(uint32_t *)place;
        uint32_t card_id = word & 0xfff;
        if (card_id == 0) continue;
        if ((uint16_t)CALL(Card_Kind, card_id) != (uint16_t)id) continue;
        {
            /* face_up (flags bit 1), and neither negated (state bit 5) nor in_use (state bit 1) */
            uint32_t state = *(uint32_t *)(place + 0x8c);
            uint32_t flags = place[6];
            if ((((flags >> 1) & ~(state >> 5) & ~(state >> 1)) & 1) == 0) continue;
        }
        word = *(uint32_t *)place;
        /* the card's serial number, Card_Serial(word) */
        if (CALL(Card_IsProhibited, card_id, ((word >> 12) & 1) + ((word >> 24) & 0x7f) * 2) != 0) continue;
        /* turns counted by the card's own effect so far */
        if ((int32_t)((place[6] >> 2) & 0xf) < limit) count++;
    }
    return count;
}

GAME_FN(0x569bf0, CDECLCALL, uint32_t, Field_CountRace, (uint32_t player, uint32_t race)) {
    uint32_t count = 0;
    for (uint32_t place = PLACE_MONSTER; place < 5; place++) {
        Place *spot = PLACE_OF(player, place);
        if (!spot->face_up) continue;
        if ((uint16_t)CALL(Monster_Race, player, place) == (uint16_t)race) count++;
    }
    return count;
}

GAME_FN(0x569c50, CDECLCALL, uint32_t, Field_CountKind, (uint32_t player, uint32_t kind)) {
    uint32_t count = 0;
    for (uint32_t place = 0; place < 11; place++) {
        uint32_t idx = PLACE_OF(player, place)->card.id;
        if ((uint16_t)CALL(Card_Kind, idx) == (uint16_t)kind) count++;
    }
    return count;
}

GAME_FN(0x569cb0, CDECLCALL, uint32_t, Player_HasToonWorld, (uint32_t player)) {
    return (int32_t)CALL(Field_FindFaceUpSpell, player, 0x3ba) >= 0 ? 1u : 0u;
}

/* counts a player's five monster places that hold a face up card of the given kind, standing the given way up */
GAME_FN(0x569cd0, CDECLCALL, int32_t, Field_CountInPosition, (uint32_t player, uint32_t kind, uint32_t defense)) {
    int32_t count = 0;
    uint8_t *rec = (uint8_t *)ADDR(Place_Card) + (player & 1) * 0xd44;
    int32_t places_left = 5;

    do {
        uint32_t card = *(uint32_t *)rec;
        if ((card & 0xfff) != 0) {
            uint16_t flags = *(uint16_t *)(rec + 0x6);
            if ((flags & 2) != 0 && (uint16_t)(flags & 1) == (uint16_t)defense) {
                if ((uint16_t)CALL(Card_Kind, card & 0xfff) == (uint16_t)kind)
                    count = count + 1;
            }
        }
        rec += 0x90;
        places_left = places_left - 1;
    } while (places_left != 0);

    return count;
}

GAME_FN(0x569d50, CDECLCALL, uint32_t, Field_CountMonsters, (uint32_t side)) {
    uint32_t count = 0;
    for (uint32_t place = 0; place < 5; place++) {
        if (PLACE_OF(side, place)->card.id != 0) count++;
    }
    return count & 0xffff;
}

/* only the face-up ones, only the ones in attack position */
GAME_FN(0x569d90, CDECLCALL, uint32_t, Field_CountMonstersIf, (uint32_t player, int32_t need_face_up, int32_t need_attack)) {
    uint32_t count = 0;
    for (int32_t place = PLACE_MONSTER; place < PLACE_SPELL; place++) {
        Place *spot = PLACE_OF(player, place);
        if (spot->card.id == 0) continue;
        if (need_face_up != 0 && !spot->face_up) continue;
        if (need_attack != 0 && spot->defense) continue;
        count++;
    }
    return count & 0xffff;
}

/* not blocked by Ground Collapse or a card that is away for a turn */
GAME_FN(0x569e10, CDECLCALL, uint32_t, Zone_IsUsable, (uint32_t player, uint32_t zone)) {
    uint32_t off = (player & 1) * 0xd44;

    /* the marks on the player itself: Player_MarkKind is links[], the spot each link came from 0x40 bytes earlier */
    Link *marks = &GAME_VAR(Link, ADDR(Player_MarkKind) + off);
    uint32_t mark_from = ADDR(Player_MarkKind) + off - 0x40;
    for (uint32_t i = 0; i < GAME_VAR(uint16_t, ADDR(Player_MarkCount) + off); i++) {
        if (marks[i].type != LINK_TARGET)
            continue;
        uint16_t from = GAME_VAR(uint16_t, mark_from + 2 * i);
        Place *source = PLACE_OF(from & 1, from >> 8);
        uint32_t kind = CALL(Card_Kind, source->card.id);
        if ((uint16_t)kind == KIND_GROUND_COLLAPSE && zone == marks[i].value) {
            /* face up, not negated, its effect not on the chain */
            if (source->face_up && !source->negated && !source->in_use)
                return 0;
        }
    }

    /* a card banished as 0x40 keeps the zone it came from blocked until it returns */
    for (uint32_t other = 0; other < 2; other++) {
        Player *other_player = PLAYER_OF(other);
        for (uint32_t i = 0; i < other_player->banished_count; i++) {
            uint16_t entry = other_player->banished_how[i];
            if ((entry & 0xff) == 0x40 && player == (entry >> 8 & 1) && zone == (entry >> 12))
                return 0;
        }
    }
    return 1;
}

GAME_FN(0x569f70, CDECLCALL, uint32_t, Zone_IsFree, (uint32_t side, int32_t idx)) {
    if (PLACE_OF(side, idx)->card.id != 0)
        return 0;
    return CALL(Zone_IsUsable, side, idx) != 0;
}

GAME_FN(0x569fc0, CDECLCALL, uint32_t, Zone_ShowBlocked, (void)) {
    uint32_t mask = 0;
    for (int32_t player = 0; player < 2; player++) {
        for (int32_t zone = 0; zone < 5; zone++) {
            if (CALL(Zone_IsUsable, player, zone) == 0)
                mask |= 1u << (player * 5 + zone);
        }
    }
    return CALL(FieldView_ShowBlocked, mask);
}

GAME_FN(0x56a000, CDECLCALL, int32_t, Field_CountFreeZones, (uint32_t side)) {
    int32_t count = 0;
    for (int32_t zone = 0; zone < 5; zone++) {
        if (CALL(Zone_IsFree, side, zone) != 0)
            count++;
    }
    return count;
}

/* a free zone, but while a fight is worked out not one a fighting monster stands in */
GAME_FN(0x56a030, CDECLCALL, uint32_t, Field_FindFreeZone, (uint32_t side)) {
    if (DUEL.flags & (1 << DUEL_FLAG_IN_DAMAGE)) {
        for (int32_t zone = 0; zone < 5; zone++) {
            if (CALL(Zone_IsFree, side, zone) == 0)
                continue;
            if (side == BATTLE.attacker && zone == BATTLE.attacker_place && BATTLE.attacker_copy.card.id != 0)
                continue;
            if (side == BATTLE.defender && zone == BATTLE.target_place && BATTLE.target_copy.card.id != 0)
                continue;
            return zone;
        }
    }
    for (int32_t zone = 0; zone < 5; zone++) {
        if (CALL(Zone_IsFree, side, zone) != 0)
            return zone;
    }
    return 0xffffffff;
}

/* tokens may not be tributed for a summon */
GAME_FN(0x56a0d0, CDECLCALL, uint32_t, Place_CanTributeForSummon, (uint32_t player, uint32_t side, uint32_t idx)) {
    uint32_t kind = CALL(Card_Kind, PLACE_OF(side, idx)->card.id) & 0xffff;
    if (kind == KIND_KURIBOH_TOKEN || kind == KIND_SHEEP_TOKEN)
        return 0;
    return CALL(Place_CanTribute, player, side, idx);
}

/* may this player tribute the card in this place, Soul Exchange taken into account */
GAME_FN(0x56a140, CDECLCALL, uint32_t, Place_CanTribute, (uint32_t player, uint32_t owner, int32_t place)) {
    uint32_t side = owner & 1;
    if ((FIELD(uint16_t, ADDR(Place_Card), place * 144 + side * 3396) & 0xfff) == 0)
        return 0;
    if (place >= 5)
        return 0;
    if ((int32_t)CALL(Field_CountActiveBoth, KIND_MASK_OF_RESTRICT) > 0)
        return 0;
    if (player != owner) {
        int32_t mark = (int32_t)CALL(Place_FindMark, owner, place, KIND_SOUL_EXCHANGE);
        if (mark < 0)
            return 0;
        if (FIELD(uint8_t, ADDR(Place_LinkValue), mark * 2 + place * 144 + side * 3396) != player)
            return 0;
    }
    return 1;
}

/* the tributes the summon can use; with Mask of Restrict on the table there are none */
GAME_FN(0x56a200, CDECLCALL, int32_t, Field_CountTributesForSummon, (uint32_t player, uint32_t except_spot)) {
    if ((int32_t)CALL(Field_CountActiveBoth, KIND_MASK_OF_RESTRICT) > 0) {
        return 0;
    }
    int32_t tributes = 0;
    for (uint32_t side = 0; side < 2; side++) {
        for (uint32_t place = 0; place < 5; place++) {
            if (PLACE_OF(side, place)->card.id != 0 && TABLE_SPOT(side, place) != except_spot) {
                tributes += (int32_t)CALL(Place_CanTributeForSummon, player, side, place);
            }
        }
    }
    return tributes;
}

GAME_FN(0x56a290, CDECLCALL, int32_t, Field_CountTributes, (uint32_t effect, uint32_t skip_spot)) {
    if ((int32_t)CALL(Field_CountActiveBoth, KIND_MASK_OF_RESTRICT) > 0) {
        return 0;
    }
    int32_t count = 0;
    for (int32_t player = 0; player < 2; player++) {
        for (int32_t place = 0; place < 5; place++) {
            if (PLACE_OF(player, place)->card.id == 0) {
                continue;
            }
            if (TABLE_SPOT(player, place) == skip_spot) {
                continue;
            }
            count += (int32_t)CALL(Place_CanTribute, effect, player, place);
        }
    }
    return count;
}

/* the spell and trap places: count face-up ones, face-down ones, the field spell too */
GAME_FN(0x56a320, CDECLCALL, uint32_t, Field_CountSpells, (uint32_t player, int32_t want_up, int32_t want_down, int32_t with_field)) {
    uint32_t count = 0;
    int32_t limit = (with_field != 0) + 10;
    uint32_t place = PLACE_SPELL;
    uint32_t base = (player & 1) * 0xd44;
    if (limit > PLACE_SPELL) {
        uint32_t spot = place;
        for (;;) {
            uint32_t offset = spot * 0x90 + base;
            if ((GAME_VAR(uint32_t, ADDR(Place_Card) + offset) & 0xfff) != 0) {
                uint32_t up_bit = GAME_VAR(uint8_t, ADDR(Place_Flags) + offset) & 2;
                int count_it;
                if (want_up == 0) {
                    if (want_down == 0) count_it = 1;
                    else count_it = (up_bit == 0);
                } else {
                    if (want_down != 0) count_it = 1;
                    else count_it = (up_bit != 0);
                }
                if (count_it) count++;
            }
            place++;
            spot = place & 0xffff;
            if (!((int32_t)spot < limit)) break;
        }
    }
    return count & 0xffff;
}

GAME_FN(0x56a3c0, CDECLCALL, uint32_t, Place_IsEmpty, (uint32_t player, int32_t place)) {
    return PLACE_OF(player, place)->card.id == 0;
}

/* the first free spell zone of a player, -1 when all five are taken */
GAME_FN(0x56a400, CDECLCALL, int32_t, Field_FindFreeSpellZone, (uint32_t player)) {
    for (int32_t place = 5; place < 10; place++) {
        if (CALL(Place_IsEmpty, player, place) != 0) {
            return place;
        }
    }
    return -1;
}

/* a field spell always has its own place free, anything else needs an empty spell or trap place */
GAME_FN(0x56a430, CDECLCALL, uint32_t, Field_HasRoomForSpell, (uint32_t player, uint32_t kind)) {
    uint16_t icon = (uint16_t)CALL(Card_SpellIcon, kind);
    if (icon != 2) {
        uint32_t side = player & 1;
        uint32_t *card = (uint32_t *)(ADDR(SpellPlace_Card) + side * 3396);
        int32_t place = PLACE_SPELL;
        while ((*card & 0xfff) != 0) {
            place++;
            card = (uint32_t *)((uint8_t *)card + 0x90);
            if (place >= 10) {
                return 0;
            }
        }
    }
    return 1;
}

/* whether one of this player's face-up monsters is a toon that Prohibition doesn't name */
GAME_FN(0x56a780, CDECLCALL, uint32_t, Field_HasActiveToon, (uint32_t player)) {
    uint8_t *monsters = (uint8_t *)(ADDR(Place_Card) + (player & 1u) * 0x0d44u);
    uint32_t place;

    for (place = 0; place < 5; place++, monsters += 0x90) {
        uint16_t id = (uint16_t)(*(uint16_t *)monsters & 0x0fffu);

        if (id != 0 && (monsters[6] & 2u) != 0) {
            if (CALL(Card_IsToon, id) != 0) {
                uint32_t word = *(uint32_t *)monsters;
                uint32_t serial = ((word >> 12) & 1u) + ((word >> 24) & 0x7fu) * 2u;

                if (CALL(Card_IsProhibited, id, serial) == 0) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

/* whether every face-up monster of this player has one of the attributes 3 to 5 */
GAME_FN(0x56a810, CDECLCALL, uint32_t, Field_LetsDrillagoPass, (uint32_t player)) {
    for (uint32_t place = 0; place < 5; place++) {
        Place *spot = PLACE_OF(player, place);
        if (spot->card.id == 0 || !spot->face_up)
            continue;
        uint32_t attribute = CALL(Monster_Attribute, player, place) & 0xffff;
        if (attribute < 3 || attribute > 5)
            return 0;
    }
    return 1;
}

/* the face-up spells among this player's spell and trap places */
GAME_FN(0x56a880, CDECLCALL, uint32_t, Field_CountFaceUpSpells, (uint32_t player)) {
    uint32_t count = 0;
    for (uint32_t place = PLACE_SPELL; place < PLACE_SPELL + 5; place++) {
        Place *spot = PLACE_OF(player, place);
        if (spot->card.id != 0 && spot->face_up && (uint16_t)CALL(Card_Type, spot->card.id) == TYPE_SPELL)
            count++;
    }
    return count;
}

GAME_FN(0x56a8e0, CDECLCALL, int32_t, Grave_CountType, (uint32_t player, int32_t type)) {
    Player *self = PLAYER_OF(player);
    if (self->grave_count == 0)
        return 0;
    int32_t count = 0;
    uint32_t i = 0;
    do {
        uint16_t grave_type = (uint16_t)CALL(Card_Type, self->grave[i].id);
        if (grave_type == (uint16_t)type)
            count++;
        i++;
    } while (i < self->grave_count);
    return count;
}

/* face-down cards on this side that may be turned up now, of one kind or all */
GAME_FN(0x56a960, CDECLCALL, int32_t, Field_CountSetReadyIn, (uint32_t unused, uint32_t side, int32_t want)) {
    uint16_t wanted = (uint16_t)want;
    int32_t count = 0;
    for (uint32_t place = 0; place < 11; place++) {
        Place *spot = PLACE_OF(side, place);
        if (spot->card.id == 0 || spot->face_up || spot->negated || !spot->may_use)
            continue;
        if (wanted == 0 || (uint16_t)CALL(Card_Kind, spot->card.id) == wanted)
            count++;
    }
    return count;
}

/* the first place holding a face-down card of this kind that may be used, or -1 */
GAME_FN(0x56a9e0, CDECLCALL, int32_t, Field_FindSetReady, (uint32_t player, uint32_t kind)) {
    for (uint32_t place = 5; place <= 10; place++) {
        Place *spot = PLACE_OF(player, place);
        uint16_t id = (uint16_t)CALL(Card_FromKind, kind);
        if (spot->card.id == id && !spot->face_up && !spot->negated && spot->may_use)
            return (int32_t)place;
    }
    return -1;
}

/* face-down spells and traps that may be used, of one kind or all */
GAME_FN(0x56aa50, CDECLCALL, uint32_t, Field_CountSetReady, (uint32_t player, uint32_t kind)) {
    return CALL(Field_CountSetReadyIn, ADDR(Player_LifePoints), player, kind);
}

/* Counts the face up monsters of the same name in both players' monster zones, the other player's side first */
GAME_FN(0x56aa70, CDECLCALL, int32_t, Field_CountSameName, (uint32_t player, uint32_t place)) {
    Place *here = PLACE_OF(player, place);
    if (!here->face_up || here->card.id == 0) return 0;
    uint32_t id = here->card.id;

    int32_t count = 0;
    for (uint32_t side = 0; side < 2; side++) {
        uint32_t owner = side == 0 ? 1 - player : player;
        for (uint32_t pos = 0; pos < 5; pos++) {
            if (side != 0 && pos == place) continue;    /* don't count the card itself */
            Place *spot = PLACE_OF(owner, pos);
            if (spot->card.id != 0 && spot->face_up && CALL(Card_SameName, spot->card.id, id) != 0)
                count++;
        }
    }
    return count;
}

/* Whether the terrain a field spell of this kind makes is the one in play */
GAME_FN(0x56b220, CDECLCALL, uint32_t, Terrain_Is, (uint32_t kind)) {
    uint16_t terrain = (uint16_t)CALL(Terrain_FromKind, kind);
    return DUEL.terrain == terrain;
}
