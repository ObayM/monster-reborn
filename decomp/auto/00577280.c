#include "../types/events.h"

/* what was tied to a card that leaves: its equips, Toon monsters, Destiny Board */
GAME_FN(0x577280, CDECLCALL, void, Place_DestroyDependents, (Place *place, uint32_t player, int32_t slot, uint32_t how)) {
    uint8_t *base = (uint8_t *)ADDR(Place_Card);
    uint32_t id = place->card.word & 0xfffu;
    uint32_t destroyed = (how >> 1) & 1u;   /* the card is destroyed, it doesn't just leave the field */
    how &= 0x10000u;
    uint32_t kind = CALL(Card_Kind, id) & 0xffffu;

    if (kind > KIND_PREMATURE_BURIAL) {
        /* Destiny Board: its Spirit Message letters go with it */
        if (kind == KIND_DESTINY_BOARD || (kind > KIND_CYCLON_LASER && kind <= KIND_SPIRIT_MESSAGE_L)) {
            if (slot >= 5) {
                if (CALL(Field_CountActive, player, KIND_DESTINY_BOARD) != 0) {
                    uint32_t off, i;
                    for (i = 5, off = 0x2d0u; off < 0x5a0u; i++, off += 0x90u) {    /* the spell row */
                        if (i != (uint32_t)slot) {
                            uint8_t *message = base + (player & 1u) * 0xd44u + off;
                            if ((*(uint32_t *)message & 0xfffu) != 0 && (*(uint8_t *)(message + 6) & 2u) != 0) {
                                uint32_t message_kind = CALL(Card_Kind, *(uint16_t *)message & 0xfffu) & 0xffffu;
                                if (message_kind == KIND_DESTINY_BOARD ||
                                    (message_kind > KIND_CYCLON_LASER && message_kind <= KIND_SPIRIT_MESSAGE_L)) {
                                    uint32_t message_id = CALL(Card_FromKind, KIND_DESTINY_BOARD) & 0xffffu;
                                    CALL(Place_SendCard, player, i, PLACE_GRAVE, how + 2u, message_id);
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
            uint32_t p, i;
            for (p = 0; p < 2; p++) {
                for (i = 0; i < 5; i++) {
                    uint8_t *toon = base + (p & 1u) * 0xd44u + i * 0x90u;
                    if ((*(uint8_t *)(toon + 6) & 2u) != 0 && CALL(Card_IsToon, *(uint16_t *)toon & 0xfffu) != 0) {
                        uint32_t word = *(uint32_t *)toon;
                        uint32_t toon_id = word & 0xfffu;
                        uint32_t toon_serial = ((word >> 12) & 1u) + ((word >> 24) & 0x7fu) * 2u;
                        if (CALL(Card_IsProhibited, toon_id, toon_serial) == 0) {
                            CALL(Place_SendCard, p, i, PLACE_GRAVE, (p != player ? 1u : 0u) + 2u + how, id);
                        }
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
        uint8_t *self = base + (player & 1u) * 0xd44u + (uint32_t)slot * 0x90u;
        if ((*(uint32_t *)self & 0xfffu) == id) {
            uint32_t state = *(uint32_t *)(self + 0x8c);
            uint32_t flags = *(uint8_t *)(self + 6);
            if ((((flags >> 1) & ~(state >> 5) & ~(state >> 1)) & 1u) != 0) {    /* face up, not negated, not in use */
                uint32_t found = CALL(Place_FindEquipped, player, slot);
                if ((found & 0xffffu) != 0xffffu) {
                    uint32_t equip_player = found & 0xffu;
                    uint32_t equip_slot = (found >> 8) & 0xffu;
                    uint8_t *equip = base + (equip_player & 1u) * 0xd44u + equip_slot * 0x90u;
                    if ((*(uint32_t *)equip & 0xfffu) != 0 && (*(uint8_t *)(equip + 6) & 2u) != 0) {
                        CALL(Place_SendCard, equip_player, equip_slot, PLACE_GRAVE,
                             (equip_player != player ? 1u : 0u) + 2u + how, id);
                    }
                }
            }
        }
    }

done:
    if (slot == 10) {
        /* a face-up field card: the terrain goes back to none, and Tornado Wall needs Umi */
        uint8_t *field = base + (player & 1u) * 0xd44u + PLACE_FIELD * 0x90u;
        if ((*(uint8_t *)(field + 6) & 2u) != 0) {
            uint32_t other = (-1u - player) & 1u;
            uint8_t *other_field = base + other * 0xd44u + PLACE_FIELD * 0x90u;
            int terrain_goes;
            if ((*(uint32_t *)other_field & 0xfffu) == 0 || (*(uint8_t *)(other_field + 6) & 2u) == 0) {
                terrain_goes = 1;
            } else {
                uint32_t bit = 1u << ((0x1au - (player << 4)) & 31u);    /* the other player's field bit in Place_Leaving */
                terrain_goes = (Place_Leaving & bit) != 0;
            }
            if (terrain_goes) {
                CALL(Event_Post, (player != 0 ? 0x8000u : 0u) | EVENT_SET_TERRAIN, 0, 0, 0);
                if ((CALL(Card_Kind, id) & 0xffffu) == KIND_UMI) {
                    uint32_t p, i;
                    for (p = 0; p < 2; p++) {
                        for (i = 5; i <= 10; i++) {
                            uint8_t *wall = base + (p & 1u) * 0xd44u + i * 0x90u;
                            if ((CALL(Card_Kind, *(uint16_t *)wall & 0xfffu) & 0xffffu) == KIND_TORNADO_WALL &&
                                (*(uint8_t *)(wall + 6) & 2u) != 0 &&
                                (*(uint8_t *)(wall + 0x8c) & 0x20u) == 0) {
                                uint32_t wall_id = CALL(Card_FromKind, KIND_TORNADO_WALL) & 0xffffu;
                                CALL(Place_SendCard, p, i, PLACE_GRAVE, (p != player ? 1u : 0u) + 2u + how, wall_id);
                            }
                        }
                    }
                }
            }
        }
    }

    /* the cards this one was tied to on the table */
    {
        uint8_t *link = (uint8_t *)place + 0x4cu;               /* links[0] */
        uint32_t n = 0;
        if (*(uint16_t *)((uint8_t *)place + 0xau) == 0) return;    /* link_count */
        for (;;) {
            uint32_t type = *link & 0xfu;                       /* links[n].type */
            uint16_t from = *(uint16_t *)(link - 0x40u);        /* link_from[n] */
            uint32_t from_player = from & 0xffu;
            uint32_t from_place = (from >> 8) & 0xffu;
            int send = 0;

            if (type == LINK_EQUIP || type == LINK_EQUIP_MARK || type == LINK_ABSORBED) {
                uint8_t *tied = base + (from_player & 1u) * 0xd44u + from_place * 0x90u;
                if ((*(uint32_t *)tied & 0xfffu) != 0) {
                    send = 1;
                }
            } else if (type == LINK_TARGET || type == LINK_WHILE_OUT || type == 7 || type == LINK_FIELD) {
                uint8_t *tied = base + (from_player & 1u) * 0xd44u + from_place * 0x90u;
                uint32_t tied_kind = CALL(Card_Kind, *(uint16_t *)tied & 0xfffu) & 0xffffu;
                if (tied_kind > KIND_SHADOW_SPELL) {
                    if (tied_kind == KIND_MASK_OF_DISPEL && (*(uint8_t *)(tied + 0x8c) & 0x20u) == 0) {
                        send = 1;
                    }
                } else if (tied_kind == KIND_SHADOW_SPELL) {
                    if ((*(uint8_t *)(tied + 0x8c) & 0x20u) == 0) {
                        send = 1;
                    }
                } else if (tied_kind == KIND_SPELLBINDING_CIRCLE || tied_kind == KIND_CALL_OF_THE_HAUNTED) {
                    if ((*(uint8_t *)(tied + 0x8c) & 0x20u) == 0 && destroyed != 0) {
                        send = 1;
                    }
                }
            }

            if (send) {
                CALL(Place_SendCard, from_player, from_place, PLACE_GRAVE, how + 2u, 0);
            }

            n++;
            link += 2;
            uint32_t count = *(uint16_t *)((uint8_t *)place + 0xau);
            if (!((int32_t)n < (int32_t)count)) break;
        }
    }
}
