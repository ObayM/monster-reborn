/* Tying cards together, equips, control of monsters */
#include "../types/events.h"

/* gives the monster to the player who should have it, or destroys it when there's no room */
GAME_FN(0x5743f0, CDECLCALL, uint32_t, Monster_SettleController, (uint32_t player, int32_t place)) {
    if (PLACE_OF(player, place)->card.id == 0)
        return 0;
    uint32_t owner = CALL(Monster_GetController, player, place);
    if (owner == player)
        return 0;
    uint32_t zone = CALL(Field_FindFreeZone, owner);
    if (zone == 0xffffffff) {
        CALL(Place_Destroy, player, place, 1, 0);
        return 1;
    }
    CALL(Place_MoveTo, player, TABLE_SPOT(player & 0xff, place & 0xff), TABLE_SPOT(owner & 0xff, zone & 0xff));
    return 1;
}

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

GAME_FN(0x5747e0, CDECLCALL, uint32_t, Event_AddLink, (uint32_t player, uint32_t from, uint32_t place, uint32_t link)) {
    return CALL(Event_Post, EVENT_OF(player, EVENT_ADD_LINK), from, place, link);
}

/* unless the monster there ignores this spell */
GAME_FN(0x574810, CDECLCALL, uint32_t, Place_AddLinkFrom, (uint32_t player, uint32_t card, uint32_t spot, uint32_t link)) {
    uint32_t type_bits = card & 0xe000;
    if ((type_bits == 0x4000 || type_bits == 0x8000 || (!type_bits && (uint16_t)CALL(Card_Type, card) == TYPE_SPELL))
        && CALL(Monster_IgnoresSpells, spot & 0xff, spot >> 8 & 0xff))
        return 0;
    CALL(Event_Post, EVENT_OF(player, EVENT_ADD_LINK), card, spot, link);
    return 1;
}

/* Removes from the card at (side, place) the link that points back to the spot `from`, if it has one. */
GAME_FN(0x574890, CDECLCALL, void, Place_DropLink, (uint32_t side, uint32_t place, uint32_t from, uint32_t only_one)) {
    int32_t link = (int32_t)CALL(Place_FindLink, side, place, from & 0xff, (from >> 8) & 0xff);
    if (link >= 0) {
        uint32_t number = ((side != 0) ? 0x8000u : 0u) | EVENT_REMOVE_LINKS;
        uint32_t spot = ((place & 0xffu) << 8) | (side & 0xffu);
        uint32_t how = ((only_one == 0 ? 1u : 0u) << 8) | LINK_EQUIP;
        CALL(Event_Post, number, from, spot, how);
    }
}

/* If the card at (side, place) carries a mark of this kind, posts that its link goes away. */
GAME_FN(0x574900, CDECLCALL, void, Place_PostMarkDrop,
        (uint32_t side, uint32_t place, uint32_t kind, uint32_t only_one)) {
    if (CALL(Place_HasMark, side, place, kind) == 0)
        return;
    uint32_t spot = ((place & 0xff) << 8) | (side & 0xff);
    uint32_t link = ((uint32_t)(only_one == 0) << 8) | LINK_MARK;
    uint32_t card = CALL(Card_FromKind, kind);
    uint32_t flags = (side != 0 ? 0x8000u : 0u) | EVENT_REMOVE_LINKS;
    CALL(Event_Post, flags, card, spot, link);
}

/* Posts EVENT_SET_LINK for a place; the 0x8000 player bit of the event comes from the first argument. */
GAME_FN(0x574960, CDECLCALL, uint32_t, Event_PostFlag, (uint32_t player, uint32_t place, uint32_t link_index)) {
    return CALL(Event_Post, EVENT_OF(player, EVENT_SET_LINK), ((link_index & 0xff) << 8) | (place & 0xff), 0, 0);
}

GAME_FN(0x574990, CDECLCALL, uint32_t, Place_LinkEquip, (uint32_t player, uint32_t from, uint32_t to)) {
    return CALL(Place_LinkCard, player, from, to, LINK_EQUIP);
}

/* Links the card at `from` to the one at `to`, and posts a trigger for it. */
GAME_FN(0x5749b0, CDECLCALL, uint32_t, Place_LinkCard, (uint32_t player, uint32_t from, uint32_t to, uint32_t kind)) {
    uint32_t from_player = from & 0xff;
    uint32_t from_place = (from >> 8) & 0xff;
    Place *card_place = PLACE_OF(from_player, from_place);

    if (kind == LINK_EQUIP) {
        if ((CALL(Card_Kind, card_place->card.id) & 0xffff) == KIND_THE_MASK_OF_REMNANTS)
            CALL(Event_Post, EVENT_OF(from_player, EVENT_SET_VALUE), from_place, 1u - (to & 0xff), 0);
        if (card_place->turns != 0)
            CALL(Event_Post, EVENT_OF(from_player, EVENT_SET_COUNTER), from_place, 0, 0);
    }

    CALL(Event_Post, EVENT_OF(player, EVENT_LINK_CARD), from, to, kind);
    return CALL(Trigger_Post, DUEL.phase.player, 0x1a, ((to & 0xffff) << 16) | (from & 0xffff));
}

/* Moves the link the card at `spot` holds to a new target, letting go of the old one first. */
GAME_FN(0x574ac0, CDECLCALL, uint32_t, Place_MoveLinkTo, (uint32_t spot, uint32_t to)) {
    uint32_t player = spot & 0xff;
    uint32_t place = (spot >> 8) & 0xff;
    uint32_t attached = CALL(Place_AttachedTo, player, place);
    uint32_t kind = CALL(Place_KindOfOwnLink, player, place) & 0xffff;

    if ((attached & 0xffff) == 0xffff) {
        kind = LINK_EQUIP;
    } else {
        CALL(Place_DropLink, attached & 0xff, (attached >> 8) & 0xff, spot & 0xffff, 1);
    }
    return CALL(Place_LinkCard, player, spot, to, kind);
}

/* Removes from every monster on the table the link that points to the card at (player, place). */
GAME_FN(0x574b50, CDECLCALL, void, Field_DropLinksTo, (uint8_t player, uint8_t place)) {
    uint32_t from = TABLE_SPOT(player, place);
    for (uint32_t side = 0; side < 2; side++)
        for (uint32_t monster = 0; monster < 5; monster++)
            CALL(Place_DropLink, side, monster, from, 1);
}

/* a stolen monster that is turned face down stays with its new player */
GAME_FN(0x574b80, CDECLCALL, void, Monster_KeepController, (uint32_t player, uint32_t place))
{
    uint32_t side = player & 1;
    Place *monster = (Place *)(ADDR(Place_Card) + place * 0x90 + side * 0xd44);

    int32_t i = monster->link_count - 1;
    if (i < 0)
        return;

    /* the links of all places seen as one array: 72 entries of two bytes for each */
    Link *link = (Link *)ADDR(Place_LinkKind) + ((uint32_t)i + place * 72 + side * 1698);
    for (; i >= 0; i--, link--) {
        uint16_t from = *(uint16_t *)((uint8_t *)link - 0x40);     /* link_from[i] */
        if (link->type != LINK_EQUIP)
            continue;

        uint32_t from_player = from & 0xff;
        uint32_t from_place = from >> 8;
        Place *equip = (Place *)(ADDR(Place_Card) + from_place * 0x90 + (from_player & 1) * 0xd44);
        if (equip->card.id == 0 || !equip->face_up || equip->negated)
            continue;

        uint32_t kind = CALL(Card_Kind, equip->card.id) & 0xffff;
        uint32_t controller;
        if (kind == KIND_SNATCH_STEAL || kind == KIND_DARK_NECROFEAR)
            controller = from_player;
        else if (kind == KIND_THE_MASK_OF_REMNANTS)
            controller = equip->value;
        else
            continue;

        CALL(Event_Post, EVENT_OF(player, EVENT_SET_LINK), (i & 0xff) << 8 | (place & 0xff), equip->card.id,
             (controller & 0xff) << 8 | LINK_CONTROL_MARK);
        return;
    }
}

/* a destroyed monster takes the cards tied to it off the table with it */
GAME_FN(0x574d10, CDECLCALL, uint32_t, Monster_DestroyAttached, (uint32_t player, int32_t place, uint32_t include_traps))
{
    uint32_t spot_offset = (uint32_t)place * 0x90 + (player & 1) * 0xd44;
    uint16_t count = *(const volatile uint16_t *)(uintptr_t)(ADDR(Place_LinkCount) + spot_offset);

    if (count != 0) {
        uint32_t link_addr = ADDR(Place_LinkKind) + spot_offset;
        uint32_t link = 0;

        do {
            uint8_t link_type = (*(const volatile uint8_t *)(uintptr_t)link_addr) & 0xf;
            /* where the tied card lies, 0x40 before the link itself: player, place from bit 8 */
            uint16_t from = *(const volatile uint16_t *)(uintptr_t)(link_addr - 0x40);
            uint32_t from_player = (uint32_t)(from & 0xff);
            uint32_t from_place = (uint32_t)((from >> 8) & 0xff);
            uint32_t other_offset = from_place * 0x90 + (from_player & 1) * 0xd44;

            if (link_type == LINK_EQUIP || link_type == LINK_EQUIP_MARK || link_type == LINK_ABSORBED) {
                if ((*(const volatile uint32_t *)(uintptr_t)(ADDR(Place_Card) + other_offset) & 0xfff) != 0) {
                    CALL(Place_Destroy, from_player, from_place, 0, 0);
                }
            } else if (link_type == LINK_TARGET || link_type == LINK_WHILE_OUT || link_type == 7 || link_type == LINK_FIELD) {
                uint32_t kind = CALL(Card_Kind,
                    (uint32_t)(*(const volatile uint16_t *)(uintptr_t)(ADDR(Place_Card) + other_offset) & 0xfff)
                ) & 0xffff;

                if (kind == KIND_SHADOW_SPELL || kind == KIND_MASK_OF_DISPEL) {
                    if ((*(const volatile uint8_t *)(uintptr_t)(ADDR(Place_State) + other_offset) & 0x20) == 0) {
                        CALL(Place_Destroy, from_player, from_place, 0, 0);
                    }
                } else if (kind == KIND_SPELLBINDING_CIRCLE || kind == KIND_CALL_OF_THE_HAUNTED) {
                    if ((*(const volatile uint8_t *)(uintptr_t)(ADDR(Place_State) + other_offset) & 0x20) == 0 &&
                        include_traps != 0) {
                        CALL(Place_Destroy, from_player, from_place, 0, 0);
                    }
                }
            }

            link++;
            link_addr += 2;
        } while ((int32_t)link <
                 (int32_t)(uint16_t)(*(const volatile uint16_t *)(uintptr_t)(ADDR(Place_LinkCount) + spot_offset)));
    }

    uint32_t result = (uint32_t)place;
    if (place < 5) {
        result = CALL(Field_DropLinksTo, player, place);
    }
    return result;
}

/* Destroys the monster a card like Relinquished holds absorbed, wherever it lies */
GAME_FN(0x574eb0, CDECLCALL, void, Monster_DestroyAbsorbed, (uint32_t player, uint32_t place)) {
    Place *spot = PLACE_OF(player, place);

    for (uint32_t i = 0; i < spot->link_count; i++) {
        if (spot->links[i].type == LINK_ABSORBED) {
            uint16_t from = spot->link_from[i];
            CALL(Place_Destroy, from & 0xff, from >> 8, 1, spot->card.id);
        }
    }
}

GAME_FN(0x579790, CDECLCALL, uint32_t, Player_AddMark, (uint32_t player, uint32_t from, uint32_t value)) {
    uint32_t flags = (player & 0xff) | 0xb00;
    return CALL(Event_AddLink, player, from, flags, value);
}

GAME_FN(0x5797c0, CDECLCALL, uint32_t, Player_DropMark, (uint32_t player, uint32_t from, uint32_t value)) {
    return CALL(Place_PostMarkDrop, player, 0xb, from, value);
}
