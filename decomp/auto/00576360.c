#include "../types/duel.h"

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
