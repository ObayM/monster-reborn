#include "../types/events.h"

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
