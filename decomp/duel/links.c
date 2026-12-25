/* What cards do to each other: links and marks */
#include "../types/duel.h"

/* drops one of the effects on a card and closes the gap behind it */
GAME_FN(0x5695e0, CDECLCALL, void, Place_RemoveLink, (uint32_t player, uint32_t place, int32_t index)) {
    Place *spot = PLACE_OF(player, place);
    uint16_t count = spot->link_count;
    if (index < (int32_t)(uint32_t)count) {
        count--;
        spot->link_count = count;
        for (int32_t i = index; i < (int32_t)(uint32_t)spot->link_count; i++) {
            spot->link_from[i] = spot->link_from[i + 1];
            spot->links[i] = spot->links[i + 1];
        }
    }
}

/* Adds a link to a place and returns the byte offset of its entry in the flat link table */
GAME_FN(0x56ab60, CDECLCALL, uint32_t, Place_AddLink, (uint32_t spot, uint32_t from, uint32_t link)) {
    uint32_t place = (spot >> 8) & 0xff;
    uint32_t player = spot & 1;
    uint32_t base = place * 0x90 + player * 0xd44;
    volatile uint16_t *count = (volatile uint16_t *)(uintptr_t)(ADDR(Place_LinkCount) + base);
    uint32_t offset = ((uint32_t)*count + base / 2) * 2;

    *(volatile uint16_t *)(uintptr_t)(ADDR(Place_LinkFrom) + offset) = (uint16_t)from;
    *(volatile uint16_t *)(uintptr_t)(ADDR(Place_LinkKind) + offset) = (uint16_t)link;
    *count = *count + 1;
    return offset;
}

/* Removes the links of a place to another one; with all zero, only the first */
GAME_FN(0x56abe0, CDECLCALL, void, Place_RemoveLinksFrom, (uint32_t spot, uint32_t from, uint32_t all)) {
    uint32_t player = spot & 0xff;
    uint32_t place = (spot >> 8) & 0xff;
    Place *self = PLACE_OF(player, place);

    if (self->link_count == 0) return;
    for (int32_t i = 0; i < (int32_t)self->link_count; ) {
        uint8_t type = self->links[i].type;
        if (type >= LINK_EQUIP && type <= LINK_FIELD && type != LINK_MARK &&
            self->link_from[i] == (uint16_t)from) {
            CALL(Place_RemoveLink, player, place, (uint32_t)i);
            if (all == 0) return;
            continue;   /* the list has shifted, look at the same index again */
        }
        i++;
    }
}

/* removes every mark at a place that points at the given target */
GAME_FN(0x56aca0, CDECLCALL, uint32_t, Place_RemoveMarksFrom, (uint32_t spot, uint32_t target, int32_t keep_going)) {
    uint32_t player = spot & 0xff;
    uint32_t place = (spot >> 8) & 0xff;
    Place *self = PLACE_OF(player, place);

    /* the original leaves stray values in eax; the return value mirrors them */
    uint32_t leftover = place * 0x90;

    if (self->link_count == 0) return leftover;

    for (int32_t index = 0; index < (int32_t)self->link_count; ) {
        uint8_t kind = self->links[index].type;
        uint16_t from = self->link_from[index];

        leftover = (leftover & 0xffffff00u) | kind;

        if (kind == LINK_MARK || (kind >= LINK_LASTING_MARK && kind <= LINK_CONTROL_MARK)) {
            uint16_t wanted = from & 0xe000;
            leftover = wanted;
            if (wanted == 0) wanted = from;

            if (wanted == (uint16_t)target) {
                CALL(Place_RemoveLink, player, place, index);
                leftover = (uint32_t)keep_going;
                if (keep_going == 0) return leftover;
                continue;   /* the removed link was replaced, look at this slot again */
            }
        }
        index++;
    }
    return leftover;
}

/* Every face-up Prohibition on the table drops the lasting mark naming the given card. */
GAME_FN(0x56ad50, CDECLCALL, void, Prohibition_ForgetCard, (const uint32_t *card_word)) {
    uint32_t serial = Card_Serial(*card_word);

    for (uint32_t player = 0; player < 2; player++) {
        for (uint32_t place = PLACE_SPELL; place <= PLACE_FIELD; place++) {
            Place *spot = PLACE_OF(player, place);
            if ((uint16_t)CALL(Card_Kind, spot->card.id) != KIND_PROHIBITION) continue;

            /* face up, not negated, not on the chain */
            if (!spot->face_up || spot->negated || spot->in_use) continue;

            int32_t i = (int32_t)spot->link_count - 1;
            if (i < 0) continue;

            Link *link = &spot->links[i];
            do {
                if (link->type == LINK_LASTING_MARK) {
                    uint32_t id = CALL(Card_FromKind, KIND_PROHIBITION);
                    if (spot->link_from[i] == (uint16_t)id && link->value == serial) {
                        CALL(Place_RemoveLink, player, place, i);
                    }
                }
                i--;
                link--;
            } while (i >= 0);
        }
    }
}

/* counts the turn marks on every card down, and drops the links that have run out */
GAME_FN(0x56aea0, CDECLCALL, void, Field_CountDownMarks, (void)) {
    for (uint32_t player = 0; player < 2; player++) {
        uint32_t side = player & 1;
        int32_t link_base = 0;      /* where this place's links start among Place_LinkKind's entries */
        int32_t place = 0;
        uint8_t *count = (uint8_t *)(ADDR(Place_LinkCount) + side * 3396u);
        do {
            /* the player's own place has no card, but its marks are counted all the same */
            if ((*(uint16_t *)(count - 0xa) & 0xfff) != 0 || link_base == PLACE_ITSELF * 0x48) {
                int32_t index = (int32_t)(uint32_t)*(uint16_t *)count - 1;
                if (index >= 0) {
                    /* side * 1698u: the distance to the other player's links, in entries */
                    uint16_t *link = (uint16_t *)(ADDR(Place_LinkKind)
                        + (uint32_t)(link_base + (int32_t)(side * 1698u) + index) * 2u);
                    do {
                        uint32_t kind = *(uint8_t *)link & 0xf;
                        if (kind == 0) {
                            CALL(Place_RemoveLink, player, (uint32_t)place, (uint32_t)index);
                        } else if (kind == LINK_MARK || kind == LINK_STATS_MARK) {
                            uint32_t word = *link;
                            uint32_t turns = (word >> 4) & 0xf;
                            if (turns == 0) {
                                CALL(Place_RemoveLink, player, (uint32_t)place, (uint32_t)index);
                            } else {
                                *link = (uint16_t)(((turns + 0xfff) << 4) | (word & 0xff0f));
                            }
                        }
                        index--;
                        link--;
                    } while (index >= 0);
                }
            }
            link_base += 0x48;
            place++;
            count += 0x90;
        } while (link_base <= 0x318);
    }
}

/* stores one link of a place: where the card behind it lies and what the link is.
 * The first argument packs the player and the place (TABLE_SPOT) */
GAME_FN(0x56b1c0, CDECLCALL, void, Place_SetLink, (uint32_t spot, uint32_t index, uint32_t from, uint32_t kind)) {
    Place *here = PLACE_OF(spot & 1, (spot >> 8) & 0xff);
    here->link_from[index] = (uint16_t)from;
    *(uint16_t *)&here->links[index] = (uint16_t)kind;
}

/* The spot of the card linked to this one as an equip or the like, 0xffff if there is none */
GAME_FN(0x56b250, CDECLCALL, uint32_t, Place_FindEquipped, (uint32_t player, uint32_t place)) {
    uint32_t self = ADDR(Place_Card) + place * 0x90u + (player & 1u) * 0xd44u;
    if ((*(volatile uint32_t *)self & 0xfffu) == 0) {
        return (place & 0xffff0000u) | 0xffffu;
    }

    uint32_t other_player = 0;
    do {
        uint32_t other_place = 0;
        do {
            uint32_t found = ADDR(Place_Card) + (other_player & 1u) * 0xd44u + other_place * 0x90u;
            if ((*(volatile uint32_t *)found & 0xfffu) != 0 &&
                (*(volatile uint8_t *)(found + 0x06u) & 2u) != 0) {
                uint32_t count = *(volatile uint16_t *)(found + 0x0au);
                uint32_t i = 0;
                while (i < count) {
                    switch (*(volatile uint8_t *)(found + 0x4cu + i * 2u) & 0x0fu) {
                        case LINK_EQUIP:
                        case LINK_TARGET:
                        case LINK_EQUIP_MARK:
                        case LINK_ABSORBED:
                        case LINK_WHILE_OUT:
                        case 7:
                        case LINK_FIELD:
                            if (*(volatile uint16_t *)(found + 0x0cu + i * 2u) ==
                                (uint16_t)(((place & 0xffu) << 8) | (player & 0xffu))) {
                                return (other_place << 8) | other_player;
                            }
                            break;
                        default:
                            break;
                    }
                    i++;
                }
            }
            other_place++;
        } while (other_place < 5u);
        other_player++;
    } while (other_player < 2u);

    return 0xffffu;
}

/* Rewrite the links that point at a card so they point at its new place, for when the card moves */
GAME_FN(0x56b360, CDECLCALL, uint32_t, Field_RepointLinks, (uint32_t old_spot, uint32_t new_spot))
{
    uint32_t old_player = old_spot & 0xff;
    uint32_t old_place = (old_spot >> 8) & 0xff;
    uint16_t new_target = (uint16_t)new_spot;
    uint32_t player;

    for (player = 0; player < 2; player++) {
        uint8_t *table = (uint8_t *)ADDR(Place_LinkCount) + (player & 1) * 0xd44;
        uint32_t place;

        for (place = 0; place < 11; place++) {
            uint8_t *link_count = table + place * 0x90;
            uint8_t *card = link_count - 0xa;
            uint32_t count;
            uint32_t i;
            uint8_t *from;

            if ((FIELD(uint32_t, card, 0) & 0xfff) == 0)
                continue;

            count = FIELD(uint16_t, link_count, 0);
            if (count == 0)
                continue;

            i = 0;
            from = link_count + 2;
            do {
                uint16_t target = FIELD(uint16_t, from, 0);
                uint32_t target_player = target & 0xff;
                uint32_t target_place = (target >> 8) & 0xff;
                uint8_t type = FIELD(uint8_t, from, 0x40) & 0x0f;   /* links[i].kind; 6 and 7 are the kinds that follow a card around */

                if ((type == LINK_TARGET || (type > 5 && type <= 7)) &&
                    target_player == old_player && target_place == old_place) {
                    FIELD(uint16_t, from, 0) = new_target;
                }

                i++;
                count = FIELD(uint16_t, link_count, 0);
                from += 2;
            } while ((int32_t)i < (int32_t)count);
        }
    }

    return 2;
}

/* Aqua Chorus counts only while the monster it is asked for has a namesake on the table */
GAME_FN(0x56d520, CDECLCALL, int32_t, Monster_CountAquaChorus, (uint32_t player, uint32_t place)) {
    int32_t count = (int32_t)CALL(Field_CountActiveBoth, KIND_AQUA_CHORUS);
    if (count > 0 && (int32_t)CALL(Field_CountSameName, player, place) > 0)
        return count;
    return 0;
}

/* what Relinquished holds */
GAME_FN(0x56d560, CDECLCALL, uint32_t, Place_FindAbsorbed, (uint32_t player, uint32_t place)) {
    uint32_t owner = player & 1;
    uint32_t base = place * 0x90 + owner * 0xd44;
    int32_t count = (int32_t)*(volatile uint16_t *)(base + ADDR(Place_LinkCount));

    if (count > 0) {
        uint32_t link = base + ADDR(Place_LinkKind);
        int32_t i = 0;
        do {
            uint8_t kind = *(volatile uint8_t *)link;
            uint16_t from = *(volatile uint16_t *)(link - 0x40);
            if ((kind & 0xf) == LINK_ABSORBED) {
                return (base & 0xffff0000) | (uint32_t)from;
            }
            ++i;
            link += 2;
        } while (i < count);
    }
    return (base & 0xffff0000) | 0xffff;
}

/* how many equip cards, held monsters and the like still lie behind this one */
GAME_FN(0x56d5c0, CDECLCALL, uint32_t, Monster_CountEquips, (uint32_t player, uint32_t place)) {
    uint32_t result = 0;
    uint32_t table_off = (player & 1u) * 0xd44u + place * 0x90u;
    uint32_t count = GAME_VAR(uint16_t, ADDR(Place_LinkCount) + table_off);
    uint32_t i;

    for (i = 0; i < count; ++i) {
        uint32_t entry_off = table_off + i * 2u;
        uint8_t kind = (uint8_t)(GAME_VAR(uint8_t, ADDR(Place_LinkKind) + entry_off) & 0x0fu);
        uint16_t from = GAME_VAR(uint16_t, ADDR(Place_LinkFrom) + entry_off);

        if (kind == LINK_EQUIP || kind == LINK_EQUIP_MARK || kind == LINK_ABSORBED) {
            uint32_t other_off = (from & 1u) * 0xd44u + (from >> 8 & 0xffu) * 0x90u;

            if ((GAME_VAR(uint32_t, ADDR(Place_Card) + other_off) & 0xfffu) != 0)
                result++;
        }
    }

    return result;
}

/* how many cards linked to this one are of the given kind */
GAME_FN(0x56d660, CDECLCALL, int32_t, Place_CountLinkedKind, (uint32_t player, int32_t place, int32_t kind))
{
    uint32_t stride = 0x90u * (uint32_t)place + 0xd44u * (player & 1);
    uint16_t wanted = (uint16_t)kind;
    int32_t matches = 0;

    if (*(uint16_t *)(uintptr_t)(ADDR(Place_LinkCount) + stride) == 0)
        return 0;

    int32_t i = 0;
    do {
        /* one entry of the link table: the kind in its low nibble, the card behind it 0x40 bytes earlier */
        uint8_t *link = (uint8_t *)(uintptr_t)(ADDR(Place_LinkKind) + stride + 2u * (uint32_t)i);
        uint8_t type = (uint8_t)(*link & 0x0f);
        uint16_t from = *(uint16_t *)(link - 0x40);
        if (type == LINK_EQUIP || type == LINK_TARGET || type == LINK_WHILE_OUT || type == 7 || type == LINK_FIELD) {
            uint32_t word = *(uint16_t *)(uintptr_t)(ADDR(Place_Card)
                + 0x90u * (uint32_t)((from >> 8) & 0xff) + 0xd44u * (uint32_t)(from & 1));
            word &= 0xfff;
            uint32_t card_kind = CALL(Card_Kind, word);
            if ((uint16_t)card_kind == wanted)
                matches++;
        }
        i++;
    } while (i < (int32_t)*(uint16_t *)(uintptr_t)(ADDR(Place_LinkCount) + stride));

    return matches;
}

/* like Place_CountAttached, but a monster that ignores spells isn't touched by spell cards */
GAME_FN(0x56d740, CDECLCALL, uint32_t, Place_CountAffecting, (uint32_t player, uint32_t place, uint32_t kind)) {
    uint32_t id = CALL(Card_FromKind, kind);
    if ((uint16_t)CALL(Card_Type, id) == TYPE_SPELL && CALL(Monster_IgnoresSpells, player, place) != 0)
        return 0;
    return CALL(Place_CountAttached, player, place, kind);
}

/* how many cards of this kind on the table work on this one */
GAME_FN(0x56d790, CDECLCALL, int32_t, Place_CountAttached, (uint32_t player, int32_t place, int32_t kind))
{
    Place *self = PLACE_OF(player, place);
    if (self->link_count == 0)
        return 0;

    int32_t count = 0;
    for (int32_t i = 0; i < self->link_count; i++) {
        Link *link = &self->links[i];
        uint8_t type = link->type;
        if (type != LINK_EQUIP && type != LINK_TARGET && !(type >= LINK_WHILE_OUT && type <= LINK_FIELD))
            continue;
        uint16_t from = self->link_from[i];
        Place *source = PLACE_OF(from & 1, from >> 8);
        uint32_t id = source->card.id;
        if ((uint16_t)CALL(Card_Kind, id) == (uint16_t)kind && !source->negated &&
            CALL(Card_IsProhibited, id, Card_Serial(source->card.word)) == 0)
            count++;
    }
    return count;
}

/* how many cards of this kind work on the card in this place: those linked to it by an equip,
 * a target link, a while-face-up link or a field link, leaving out negated ones */
GAME_FN(0x56d8d0, CDECLCALL, uint32_t, Place_CountAttachedBy,
        (uint32_t player, uint32_t place, uint32_t kind, uint32_t match_card))
{
    uint32_t count = 0;
    uint32_t type = CALL(Card_Type, CALL(Card_FromKind, kind));

    if ((uint16_t)type == TYPE_SPELL && CALL(Monster_IgnoresSpells, player, place) != 0)
        return 0;

    uint32_t region = place * 0x90 + (player & 1) * 0xd44;
    for (uint32_t i = 0; i < *(uint16_t *)(ADDR(Place_LinkCount) + region); i++) {
        uint8_t link_kind = *(uint8_t *)(ADDR(Place_LinkKind) + region + i * 2) & 0xf;
        if (link_kind == LINK_EQUIP || link_kind == LINK_TARGET || link_kind == LINK_WHILE_OUT
                || link_kind == 7 || link_kind == LINK_FIELD) {
            uint16_t from = *(uint16_t *)(ADDR(Place_LinkFrom) + region + i * 2);
            uint32_t from_card = from & 0xff;
            uint32_t source = (from >> 8) * 0x90 + (from_card & 1) * 0xd44;
            uint32_t id = *(uint16_t *)(ADDR(Place_Card) + source) & 0xfff;
            if (from_card == match_card
                    && (*(uint8_t *)(ADDR(Place_State) + source) & (1 << PLACE_FLAG_NEGATED)) == 0) {
                uint32_t source_kind = CALL(Card_Kind, id);
                if ((uint16_t)source_kind == (uint16_t)kind)
                    count++;
            }
        }
    }
    return count;
}

/* a mark is an effect that stays after its card is gone */
GAME_FN(0x56da10, CDECLCALL, int32_t, Place_FindMark, (uint32_t side, int32_t idx, int32_t kind))
{
    Place *place = PLACE_OF(side, idx);
    for (int32_t i = 0; i < (int32_t)place->link_count; i++) {
        uint32_t type = place->links[i].type;
        if (type == LINK_MARK || type == LINK_LASTING_MARK || type == LINK_STATS_MARK || type == LINK_CONTROL_MARK) {
            /* a mark names its card instead of where it lies */
            if ((uint16_t)CALL(Card_Kind, place->link_from[i]) == (uint16_t)kind)
                return i;
        }
    }
    return -1;
}

/* how many marks on a place name a card of the given kind */
GAME_FN(0x56daa0, CDECLCALL, int32_t, Place_CountMarks, (uint32_t side, int32_t slot, int16_t kind))
{
    Place *place = PLACE_OF(side, slot);
    int32_t count = 0;
    for (int32_t i = 0; i < (int32_t)place->link_count; i++) {
        uint32_t type = place->links[i].type;
        if (type == LINK_MARK || type == LINK_LASTING_MARK || type == LINK_STATS_MARK || type == LINK_CONTROL_MARK) {
            if ((int16_t)CALL(Card_Kind, place->link_from[i]) == kind)
                count++;
        }
    }
    return count;
}

GAME_FN(0x56db30, CDECLCALL, uint32_t, Place_HasMark, (uint32_t side, uint32_t idx, uint32_t kind))
{
    return (int32_t)CALL(Place_FindMark, side, idx, kind) >= 0;
}

/* Finds the first mark on a place that names a card with the given tag in its link source */
GAME_FN(0x56db60, CDECLCALL, int32_t, Place_FindMarkTag, (uint32_t side, int32_t slot, uint32_t tag)) {
    Place *place = PLACE_OF(side, slot);
    uint32_t count = place->link_count;
    for (uint32_t i = 0; i < count; i++) {
        uint8_t kind = place->links[i].type;
        if (kind == LINK_MARK || (kind >= LINK_LASTING_MARK && kind <= LINK_CONTROL_MARK)) {
            if ((uint16_t)(place->link_from[i] & 0xe000) == (uint16_t)tag)
                return i;
        }
    }
    return -1;
}

GAME_FN(0x56dbe0, CDECLCALL, uint32_t, Place_HasMarkTag, (uint32_t side, uint32_t slot, uint32_t tag))
{
    return (int32_t)CALL(Place_FindMarkTag, side, slot, tag) >= 0;
}

/* finds on a card the link to the card lying at the given place */
GAME_FN(0x56dc10, CDECLCALL, int32_t, Place_FindLink,
        (uint32_t side, uint32_t idx, uint32_t target_player, uint32_t target_place))
{
    Place *place = PLACE_OF(side, idx);
    if (place->card.id == 0)
        return -1;

    for (uint32_t i = 0; i < place->link_count; i++) {
        uint32_t type = place->links[i].type;
        if (type == LINK_EQUIP || type == LINK_TARGET || (type >= 4 && type <= 8)) {
            uint32_t spot = place->link_from[i];
            if ((spot & 0xff) == target_player && (spot >> 8) == target_place)
                return (int32_t)i;
        }
    }
    return -1;
}

// Counts the player's face up table cards the given effect reaches.
GAME_FN(0x56dcc0, CDECLCALL, uint32_t, Field_CountAffected, (uint32_t player, uint32_t value)) {
    uint32_t count = 0;

    for (uint32_t place = 0; place < 5; place++) {
        Place *spot = PLACE_OF(player, place);
        if (spot->card.id != 0 && spot->face_up) {
            if (CALL(Place_CountAffecting, player, place, value) != 0) {
                count++;
            }
        }
    }
    return count;
}

/* the place this card is equipped to or works on, 0xffff if none */
GAME_FN(0x56fb40, CDECLCALL, uint32_t, Place_AttachedTo, (uint32_t player, uint32_t place))
{
    uint32_t table_index = place * 0x24u + (player & 1u) * 0x351u;

    if ((*(uint32_t *)(ADDR(Place_Card) + table_index * 4u) & 0xfffu) != 0u) {
        uint32_t from_player;
        for (from_player = 0; (int32_t)from_player < 2; from_player++) {
            uint32_t from_place;
            for (from_place = 0; from_place <= 10u; from_place++) {
                int32_t link = (int32_t)CALL(Place_FindLink, from_player, from_place, player, place);
                if (link >= 0) {
                    return (from_place << 8) | from_player;
                }
            }
        }
    }
    return 0xffffu;
}

/* the kind of the link another table card has to this one, 0 in an empty place and 0xffff0000 if there is none */
GAME_FN(0x56fbc0, CDECLCALL, uint32_t, Place_KindOfOwnLink, (uint32_t player, uint32_t place)) {
    uint32_t from_player;
    uint32_t from_place;
    uint32_t last = 0;
    uint32_t owner = player & 1u;
    uint32_t offset = place * 0x90u + owner * 0xd44u;

    if ((GAME_VAR(uint32_t, ADDR(Place_Card) + offset) & 0x0fffu) == 0u)
        return 0u;

    for (from_player = 0u; from_player < 2u; ++from_player) {
        for (from_place = 0u; from_place <= PLACE_FIELD; ++from_place) {
            uint32_t link = CALL(Place_FindLink, from_player, from_place, player, place);
            if ((int32_t)link >= 0) {
                /* twice this index is the kind byte's offset from Place_LinkKind */
                uint32_t slot = link + from_place * 0x48u;
                uint32_t at = slot + (from_player & 1u) * 0x6a2u;
                uint8_t kind = (uint8_t)(GAME_VAR(uint8_t, ADDR(Place_LinkKind) + at * 2u) & 0x0fu);
                return (slot & 0xffff0000u) | (uint32_t)kind;
            }
            last = link;
        }
    }

    return last & 0xffff0000u;
}

/* whether the equip card lying at a place fits on the chosen target: builds the card's effect and asks the checker */
GAME_FN(0x56fc50, CDECLCALL, uint32_t, Place_EquipFits, (uint32_t player, uint32_t place, uint32_t target_spot, uint32_t target_serial)) {
    Effect effect;
    uint32_t card_word = PLACE_OF(player, place)->card.word;

    effect.id = card_word & 0xfff;
    effect.targets[0] = 0;
    effect.targets[1] = 0;
    effect.from = 0;
    effect.flags = 0;
    effect.targets[2] = 0;
    effect.targets[3] = 0;
    effect.targets[4] = 0;
    effect.value = 0;

    effect.from = (player & 1) | (place & 0x1f) << 1;

    /* the card's serial number, as the effect records it */
    effect.flags ^= (uint16_t)(Card_Serial(card_word) << 5 & 0x1fe0);

    uint32_t target = (target_serial & 0xff) << 8 | (target_spot & 0xff);
    if ((uint16_t)CALL(Place_KindOfOwnLink, player, place) != LINK_ABSORBED) {
        return CALL(Equip_FitsMonster, &effect, target);
    }
    return CALL(Target_FreeRelinquished, &effect, target);
}
