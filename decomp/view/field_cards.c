/* Finding cards on the field and their state */
#include "../types/card_view.h"
#include "../types/duel.h"

GAME_EMPTY_INIT(0x41ce40, CardViews_StaticInit)
GAME_EMPTY_INIT(0x41ce70, CardViews_StaticInitMoves)

/* Looks up a record sub-block and, when found, passes it to Pile_StartFlash */
GAME_FN(0x41cea0, CDECLCALL, uint32_t, CardViews_FlashPile, (int32_t index, uint32_t kind)) {
    uint32_t pile = CALL(CardViews_GetPile, index, kind);
    if (pile != 0) {
        return CALL(Pile_StartFlash, pile);
    }
    return 0;
}

/* thin cdecl wrapper: runs the object at global Duel_CardViews through method CardViews_AnyMoving and keeps the low byte */
GAME_FN(0x41cec0, CDECLCALL, uint8_t, CardViews_IsBusy, (void)) {
    return (uint8_t)(CALL(CardViews_AnyMoving, Duel_CardViews) & 0xff);
}

/* finds the view of one of a player's cards: places 0 to 10 are table slots, place 0xb is the hand */
GAME_FN(0x41cee0, CDECLCALL, int32_t, CardViews_Get, (int32_t player, int32_t place, uint32_t index)) {
    SideViews *side = &((CardViews *)(uintptr_t)Duel_CardViews)->side[player];

    if (place == 0xb) {
        SharedRef *cards = (SharedRef *)side->hand.first;
        if (cards) {
            int32_t count = (int32_t)(side->hand.last - side->hand.first) >> 4;
            if (index < (uint32_t)count) {
                void *view = cards[index].obj;
                if (view) return (int32_t)(uintptr_t)view;
            }
        }
        return 0;
    }
    if (place > 0xa) return 0;

    int32_t slot;
    if (place + (int32_t)index <= 10) {
        slot = place + (int32_t)index;
    } else if ((int32_t)index < 0x10) {
        slot = place;
    } else {
        slot = place + 0x10;    /* the second row */
    }
    return (int32_t)(uintptr_t)side->table[slot].obj;
}

/* the pile object of one of a player's piles, selected by place 0xc to 0xf; NULL otherwise */
GAME_FN(0x41cf60, CDECLCALL, uint32_t, CardViews_GetPile, (uint32_t player, uint32_t place)) {
    SideViews *side = &((CardViews *)Duel_CardViews)->side[player];
    switch (place) {
    case 0xc: return (uint32_t)&side->fusion;
    case 0xd: return (uint32_t)&side->deck;
    case 0xe: return (uint32_t)&side->grave;
    case 0xf: return (uint32_t)&side->banished;
    default:  return 0;
    }
}

/* whether the card view in a slot has arrived (move_progress 0x100). The upper 24 bits of the result
 * are whatever the original left in EAX, so they are kept as the old code produced them */
GAME_FN(0x41cfc0, CDECLCALL, uint32_t, CardViews_IsSettled, (uint32_t player, uint32_t place, uint32_t index)) {
    SideViews *side = &((CardViews *)Duel_CardViews)->side[player];
    CardView *view;
    if (place == 0xb) {
        SharedRef *cards = (SharedRef *)side->hand.first;
        if (cards == NULL)
            return (uint32_t)side & 0xffffff00u;
        int32_t count = (int32_t)(side->hand.last - side->hand.first) >> 4;
        if (index >= (uint32_t)count)
            return index & 0xffffff00u;
        view = (CardView *)cards[index].obj;
        if (view == NULL)
            return 0;
    } else {
        uint32_t slot = index + place;
        if ((int32_t)slot >= 0x10)
            return (uint32_t)side & 0xffffff00u;
        view = (CardView *)side->table[slot].obj;
        if (view == NULL)
            return 0;
    }
    return ((uint32_t)view & 0xffffff00u) | (view->move_progress == 0x100 ? 1u : 0u);
}

/* true while anything is still moving: the card views first, then the four piles of each side */
GAME_FN(0x41d050, THISCALL, uint32_t, CardViews_AnyMoving, (CardViews *self)) {
    int side;
    if (CALL(CardViews_AnyCardMoving, self) & 0xff) {
        return 1;
    }
    for (side = 0; side < 2; side++) {
        SideViews *views = &self->side[side];
        if (VCALL(&views->deck, 0x04) & 0xff) return 1;
        if (VCALL(&views->fusion, 0x04) & 0xff) return 1;
        if (VCALL(&views->grave, 0x04) & 0xff) return 1;
        if (VCALL(&views->banished, 0x04) & 0xff) return 1;
    }
    return 0;
}

/* Like Field_AnyMoving but skips the four piles of each side. */
GAME_FN(0x41d0c0, THISCALL, uint32_t, CardViews_AnyCardMoving, (uint8_t *self)) {
    for (int side = 0; side < 2; side++) {
        SideViews *views = (SideViews *)self;

        for (int slot = 0; slot < 16; slot++) {
            CardView *view = views->table[slot].obj;
            if (view) {
                uint32_t fn = view->vtbl + 4;
                if ((uint8_t)CALL_THIS(GAME_VAR(uint32_t, fn), view) != 0)
                    return 1;
            }
        }

        for (int slot = 16; slot < 21; slot++) {
            CardView *view = views->table[slot].obj;
            if (view) {
                uint32_t fn = view->vtbl + 4;
                if ((uint8_t)CALL_THIS(GAME_VAR(uint32_t, fn), view) != 0)
                    return 1;
            }
        }

        int32_t index;
        if (views->hand.first == NULL)
            index = 0;
        else
            index = (int32_t)(views->hand.last - views->hand.first) >> 4;
        index = index - 1;
        int32_t offset = index * 0x10;
        while (index >= 0) {
            SharedRef *ref = (SharedRef *)(views->hand.first + offset);
            CardView *card = ref->obj;
            uint32_t fn = card->vtbl + 4;
            if ((uint8_t)CALL_THIS(GAME_VAR(uint32_t, fn), card) != 0)
                return 1;
            index--;
            offset -= 0x10;
        }

        self += 0x460;
    }
    return 0;
}

/* Writes each card view in both hands its index within the hand, into the index bits (6 to 13) of its spot */
GAME_FN(0x41e360, THISCALL, void, CardViews_RenumberHands, (CardViews *self)) {
    Vector *hand = &self->side[0].hand;
    int sides = 2;
    do {
        int32_t count = 0;
        if (hand->first)
            count = (int32_t)(hand->last - hand->first) >> 4;
        uint32_t i = 0;
        if (count > 0) {
            uint32_t offset = 0;
            do {
                uint32_t index = i & 0xff;
                CardView *view = (CardView *)*(uint32_t *)(hand->first + offset + 4);
                offset += 0x10;
                i++;
                view->spot.word = (uint16_t)((index << 6) | (view->spot.word & 0xc03f));
            } while ((int32_t)i < count);
        }
        hand = (Vector *)((uint8_t *)hand + 0x460);
        sides--;
    } while (sides != 0);
}

/* slot 0x14 of a pile or card view: does it contain this point? */
static inline uint8_t Hit(uint32_t obj, uint32_t x, uint32_t y) {
    return (uint8_t)CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, obj, 0), 0x14), obj, x, y);
}

/* Finds what lies under a point and stores it in Cursor_CardObject */
GAME_FN(0x41e3d0, THISCALL, void, CardViews_HitTest, (uint32_t self, uint32_t point_x, int32_t point_y)) {
    int32_t top_row, x;
    uint32_t side, base, obj, i, zone_y;
    int32_t n;

    zone_y = CALL64(Place_GetZonePos, GAME_VAR(uint32_t, ADDR(Duel_Seats)) & 1, 0xd, 0) >> 32;
    top_row = (CardArt_MiniHeight / 2) + (int32_t)zone_y;
    if (point_y < 300) {
        side = (uint32_t)((uint8_t)~Duel_Seats) & 1;
        x = 600 - point_y;
    } else {
        side = GAME_VAR(uint32_t, ADDR(Duel_Seats)) & 1;
        x = point_y;
    }
    base = side * 0x460 + self;

    if (x < top_row) {
        obj = self + 0x3a0;
        for (n = 2; n != 0; n--) {
            if (Hit(obj, point_x, point_y)) Cursor_CardObject = obj;
            obj += 0x460;
        }
        obj = base + 0x160;
        if (Hit(obj, point_x, point_y)) Cursor_CardObject = obj;
        obj = base + 0x220;
        if (Hit(obj, point_x, point_y)) Cursor_CardObject = obj;
        obj = base + 0x2e0;
        if (Hit(obj, point_x, point_y)) Cursor_CardObject = obj;
        for (i = 0; (int32_t)i < 16; i++) {
            uint32_t o = FIELD(uint32_t, base, 0x14 + i * 0x10);
            if (o != 0 && Hit(o, point_x, point_y)) {
                Cursor_CardObject = FIELD(uint32_t, base, i * 0x10 + 0x14);
                return;
            }
        }
        return;
    }

    if (x < 600) {
        uint32_t beg = FIELD(uint32_t, base, 4);
        if (beg == 0) n = 0;
        else n = (int32_t)(FIELD(uint32_t, base, 8) - beg) >> 4;
        n--;
        while (n >= 0) {
            uint32_t o = FIELD(uint32_t, FIELD(uint32_t, base, 4), (uint32_t)n * 0x10 + 4);
            if (Hit(o, point_x, point_y)) {
                Cursor_CardObject = FIELD(uint32_t, FIELD(uint32_t, base, 4), (uint32_t)n * 0x10 + 4);
                return;
            }
            n--;
        }
        obj = base + 0x160;
        if (Hit(obj, point_x, point_y)) Cursor_CardObject = obj;
        obj = base + 0x220;
        if (Hit(obj, point_x, point_y)) Cursor_CardObject = obj;
    }
}

/* the id of the top card of a pile, given the first player's pile */
static uint32_t Pile_TopId(Card *cards, uint32_t player, uint32_t count)
{
    return cards[player * (sizeof(Player) / sizeof(Card)) + count - 1].id;
}

/* stores the card count and, except on the deck's place, moves the spot's index to the top card */
static void Pile_SetCount(Pile *pile, uint32_t count)
{
    CardSpot spot;
    spot.word = pile->spot;
    pile->count = count;
    if (spot.place != PLACE_DECK) {
        spot.index = count - 1;
        pile->spot = spot.word;
    }
}

/* Gives each of the eight drawn piles (deck, fusion, graveyard, banished, both players) its card count and top card */
GAME_FN(0x41e5d0, THISCALL, void, CardViews_SyncPiles, (CardViews *self)) {
    SideViews *side = &self->side[0];
    for (uint32_t i = 0; i < 2; i++, side++) {
        Player *player = PLAYER_OF(i);

        Pile_SetCount(&side->deck, player->deck_count);
        VCALL(&side->deck, PILE_SET_CARD, player->deck[0].id);

        Pile_SetCount(&side->fusion, player->fusion_count);
        VCALL(&side->fusion, PILE_SET_CARD, Pile_TopId(PLAYERS[0].fusion, i, player->fusion_count));

        Pile_SetCount(&side->grave, player->grave_count);
        VCALL(&side->grave, PILE_SET_CARD, Pile_TopId(PLAYERS[0].grave, i, player->grave_count));

        Pile_SetCount(&side->banished, player->banished_count);
        VCALL(&side->banished, PILE_SET_CARD, Pile_TopId(PLAYERS[0].banished, i, player->banished_count));
    }
}

/* per-side refresh of slot objects: updates hand/field slot positions and flags */
GAME_FN(0x41e7b0, THISCALL, void, CardViews_LayOut, (CardViews *self)) {
    uint8_t *base = (uint8_t *)self;
    for (uint32_t player = 0; player < 2; player++, base += 0x460) {
        int32_t layer;
        uint32_t hand_index, hand_offset;

        for (int32_t place = PLACE_FUSION; place <= PLACE_BANISHED; place++) {
            SharedRef *ref = (SharedRef *)(base + 0xd0 + (place - PLACE_FUSION) * 16);
            CardView *view = (CardView *)ref->obj;
            if (view != NULL) {
                uint32_t moving = VCALL(view, CARDVIEW_IS_MOVING) & 0xff;
                if (moving == 0) {
                    uint16_t spot_buffer;
                    uint16_t *spot_ptr = (uint16_t *)CALL(CardView_GetSpot, view, &spot_buffer);
                    uint16_t spot = *spot_ptr;
                    uint32_t add;
                    uint32_t card;
                    Pile *pile;
                    add = !((spot & 0x3e) == 0x1a && (spot & 0x3fc0) != 0);
                    card = ((CardView *)ref->obj)->card;
                    pile = (Pile *)CALL(CardViews_GetPile, player, place);
                    VCALL(pile, PILE_ADD_CARD, card, add);
                    VCALL(ref, 0x04);
                }
            }
        }

        layer = 0x810;
        SharedRef *table = (SharedRef *)(base + 0x10);
        do {
            CardView *view = (CardView *)table->obj;
            if (view != NULL) {
                if (view->move_progress == 0x100)
                    view->layer = 0x100;
                else
                    view->layer = layer;
            }
            layer--;
            table++;
        } while (layer > 0x800);

        hand_index = 0;
        hand_offset = 0;
        for (;;) {
            Vector *hand = &((SideViews *)base)->hand;
            uint8_t *first = hand->first;
            CardView *view;
            uint32_t moving;
            if (first == NULL)
                break;
            if (hand_index >= (uint32_t)((hand->last - first) >> 4))
                break;
            view = FIELD(CardView *, first, hand_offset + 4);
            moving = VCALL(view, CARDVIEW_IS_MOVING) & 0xff;
            if (moving != 0) {
                CardView *moving_view = FIELD(CardView *, ((SideViews *)base)->hand.first, hand_offset + 4);
                hand_index++;
                moving_view->layer = hand_offset + 0x800;
                hand_offset += 0x10;
            } else {
                CardView *still_view = FIELD(CardView *, ((SideViews *)base)->hand.first, hand_offset + 4);
                still_view->layer = hand_offset + 0x200;
                CardView *spot_view = FIELD(CardView *, ((SideViews *)base)->hand.first, hand_offset + 4);
                uint16_t spot_buffer, spot;
                uint32_t face_up;
                spot = *(uint16_t *)CALL(CardView_GetSpot, spot_view, &spot_buffer);
                if (player == (GAME_VAR(uint32_t, ADDR(Duel_Seats)) & 1)) {
                    face_up = 1;
                } else {
                    uint32_t open = CALL(Player_HandIsOpen, player);
                    face_up = (open != 0) ? 1 : 0;
                }
                if ((uint32_t)(spot >> 15) != face_up) {
                    CardView *move_view;
                    spot ^= 0x8000;
                    spot_buffer = spot;
                    move_view = FIELD(CardView *, ((SideViews *)base)->hand.first, hand_offset + 4);
                    CALL(CardView_MoveTo, move_view, &spot_buffer);
                }
                hand_index++;
                hand_offset += 0x10;
            }
        }
    }
}
