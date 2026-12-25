/* Mouse control of the deck editor */
#include "../types/card_tile.h"
#include "../types/deck_table.h"
#include "../types/keys.h"
#include "../types/pad.h"

#define KEY(k) CALL(Keys_IsHeld, Keys_Object, k)
#define PRESSED(b) CALL(Keys_IsPressed, Keys_Object, b)
#define ROW(area) (&self->rows[area])
#define TILES(row) ((SharedRef *)(row)->first)
#define SELECTED ((CardTile *)DeckTable_SelectedTile)

static int row_count(Vector *row)
{
    return row->first ? (int)((uint8_t *)row->last - (uint8_t *)row->first) >> 4 : 0;
}

static void drop_pickup(DeckTable *self)
{
    DeckTable_SelectedTile = 0;
    self->held = 0;
    self->holding = 0;
}

/* bit 14 of the card's Trunk_Cards entry */
static void mark_seen(CardTile *card)
{
    GAME_VAR(uint8_t, 0xa53ccd + (int)card->card * 2) |= 0x40;
}

/* the deck editor for one frame: reads mouse and keys, picks up, puts down and points at cards */
GAME_FN(0x4690e0, THISCALL, uint32_t, DeckTable_Update, (DeckTable *self)) {
    if (self->dialog.obj) return 0;
    uint32_t mouse = (uint32_t)Mouse_Object;
    uint32_t state = 0;
    uint8_t click, cancel, second, other, over_tile = 0, on_selected = 0, was_dragging = 0;
    int x, y;
    VCALL(mouse, 0x14, &click, &cancel);
    VCALL(mouse, 0x30, &second, &other);
    VCALL(mouse, 4, &x, &y);
    uint32_t shift_held = KEY(KEY_SHIFT);
    uint8_t undo_held = KEY(0x16), cancel_held = KEY(KEY_CANCEL);
    int hover_row = CALL(DeckTable_RowAt, self, x, y);
    if (!self->held) DeckTable_PointedTile = 0;

    if (!DeckTable_CardsMoving && (uint8_t)KEY(0x16)) {
        uint32_t pad = CALL(KeyBindings_GetDevice, Keys_Object, 0);
        if ((uint8_t)VCALL(pad, PAD_IS_PRESSED, 0x2c)) {
            uint32_t way = KEY(KEY_SHIFT);
            CALL(DeckTable_UndoOrRedo, self, way);
        } else {
            pad = CALL(KeyBindings_GetDevice, Keys_Object, 0);
            if ((uint8_t)VCALL(pad, PAD_IS_PRESSED, 0x15))
                CALL(DeckTable_UndoOrRedo, self, 1);
        }
    }

    /* drop the cards that are gone, number the rest, and find the one under the mouse */
    SharedRef *item;
    int hit_row, hit_index;
    for (int area = 0, order = 1; area < 4; area++, order = 1) {
        Vector *tiles = ROW(area);
        for (int k = 0; k < row_count(tiles); k++) {
            SharedRef *at = &TILES(tiles)[k];
            CardTile *card = (CardTile *)at->obj;
            if (card->remove) {
                CALL(Vector_AssignRefs, at + 1, tiles->last, at);
                CALL(Vector_DestroyRefs, (SharedRef *)tiles->last - 1, tiles->last);
                tiles->last -= sizeof(SharedRef);
                continue;
            }
            if (!on_selected && (uint8_t)CALL(CardTile_HitTest, card, x, y)) {
                item = &TILES(tiles)[k];
                over_tile = 1;
                on_selected = GAME_VAR(uint8_t *, ADDR(DeckTable_SelectedTile)) == (uint8_t *)item->obj;
                was_dragging = DeckTable_Dragging;
                hit_index = k;
                hit_row = area;
            }
            if (area != DECK_ROW_TRUNK) ((CardTile *)TILES(tiles)[k].obj)->base.layer = order;
            else ((CardTile *)TILES(ROW(DECK_ROW_TRUNK))[k].obj)->base.layer = order + 0x7d4;
            order++;
        }
    }
    if (!was_dragging && over_tile && !self->held) {
        CardTile *card = (CardTile *)item->obj;
        DeckTable_ShowPointed = 1;
        GAME_VAR(uint8_t *, ADDR(DeckTable_PointedTile)) = (uint8_t *)card;
    }

    uint8_t chosen = DeckTable_Dragging, grabbed = 0;
    if (click && !DeckTable_CardsMoving && !self->anim_state) {
        if (over_tile && ((CardTile *)item->obj)->base.active) {
            mark_seen((CardTile *)item->obj);
            if (FIELD(int32_t, &self->select_box, 0x164) != hover_row) CALL(DeckTable_ClearPicked, self);
            if (!undo_held) FIELD(int32_t, &self->select_box, 0x164) = hover_row;
            if (hit_row != DECK_ROW_TRUNK) {
                if (!(uint8_t)shift_held && !undo_held) DeckTable_Dragging = 1;
            } else {
                if (((CardTile *)item->obj)->copies && !(uint8_t)shift_held) DeckTable_Dragging = 1;
                CardTile *card = (CardTile *)item->obj;
                uint8_t few = card->copies < 2;
                CALL(DeckTable_PickUpTrunkCard, self, DECK_ROW_TRUNK, card->card, hit_index, few);
            }
            self->source_row = hit_row;
            self->unknown_1bc = 2;
            self->source = hit_index;
            if (!(uint8_t)shift_held && !undo_held && (CardTile *)item->obj == DeckTable_PointedTile
                && !CALL(DeckTable_CountPicked, self) && !self->held) {
                CardTile *card = (CardTile *)item->obj;
                DeckTable_SelectedTile = (uint32_t)card;
                self->held = (uint32_t)card;
                self->holding = 1;
                grabbed = 1;
                CALL(DeckTable_SetSelection, self, self->source_row, item);
            }
            CardTile *held = (CardTile *)self->held;
            if ((CardTile *)item->obj != held) self->show_details = 0;

            if ((uint8_t)shift_held && self->source_row != DECK_ROW_TRUNK) {
                if (!chosen) {
                    int extend;
                    if (held && (CardTile *)item->obj != held && ((CardTile *)item->obj)->row == held->row) extend = 1;
                    else extend = self->selected != -1 && !held;
                    if (extend && ((CardTile *)item->obj)->row != DECK_ROW_TRUNK) {
                        for (int k = 0; k < row_count(&self->rows[self->source_row]); k++)
                            ((CardTile *)((SharedRef *)self->rows[self->source_row].first)[k].obj)->picked = 0;
                        /* pick out everything between the last one and this one */
                        Vector *here = &self->rows[hit_row];
                        void *card = item->obj;
                        SharedRef *begin = (SharedRef *)here->first, *from = &begin[self->selected], *at;
                        int step = 0, span = 0;
                        for (at = from;; at++, span++) {
                            if (at->obj == card) { step = 1; break; }
                            if (at == (SharedRef *)here->last) {
                                for (at = from, span = 0;; at--, span++) {
                                    if (at->obj == card) { step = -1; break; }
                                    if (at == begin) break;
                                }
                                break;
                            }
                        }
                        if (step && span + 1 > 0)
                            for (int k = span + 1; k; k--, from += step) ((CardTile *)from->obj)->picked = 1;
                    }
                }
                if (self->held && !grabbed) {
                    ((CardTile *)DeckTable_SelectedTile)->picked = 1;
                    drop_pickup(self);
                }
            } else {
                int moved = 0;
                if (undo_held && self->source_row != DECK_ROW_TRUNK) {
                    if (!chosen && ((CardTile *)item->obj)->row != DECK_ROW_TRUNK
                        && FIELD(int32_t, &self->select_box, 0x164) == ((CardTile *)item->obj)->row) {
                        if (held && !grabbed) {
                            ((CardTile *)DeckTable_SelectedTile)->picked = 1;
                            drop_pickup(self);
                        }
                        ((CardTile *)item->obj)->picked ^= 1;
                        DeckTable_Dragging = 0;
                        moved = 1;
                    }
                } else if (!chosen && (CardTile *)item->obj != (CardTile *)DeckTable_SelectedTile
                           && !((CardTile *)item->obj)->picked) {
                    CALL(DeckTable_ClearPicked, self);
                    CardTile *card = (CardTile *)item->obj;
                    DeckTable_SelectedTile = (uint32_t)card;
                    self->held = (uint32_t)card;
                    self->holding = 1;
                    DeckTable_PointedTile = (CardTile *)item->obj;
                    DeckTable_ShowPointed = 1;
                    self->source = hit_index;
                    self->source_row = hit_row;
                    CALL(DeckTable_SetSelection, self, hit_row, item);
                    moved = 1;
                }
                if (moved) {
                    uint32_t mode = self->mode;
                    if (mode == 0) {
                        uint32_t list = DeckEdit_Current + 0xa0;
                        uint32_t card = ((CardTile *)item->obj)->card;
                        VCALL(list, 0x24, card);
                    } else if (mode == 1) {
                        uint32_t list = (uint32_t)SideDeck_Current + 0xa0;
                        uint32_t card = ((CardTile *)item->obj)->card;
                        VCALL(list, 0x24, card);
                    }
                }
            }

            if (self->selected_row != DECK_ROW_TRUNK) {
                self->cursor_area = 1;
                self->cursor[1] = self->selected;
                self->cursor_row = self->selected_row;
            } else {
                self->cursor_area = 2;
                self->cursor[2] = self->selected;
            }
        } else {
            if (hover_row != DECK_ROW_TRUNK) {
                self->select_box.state = 1;
                if (!undo_held) FIELD(int32_t, &self->select_box, 0x164) = hover_row;
            }
            self->show_details = 0;
            if (hover_row >= 0 && hover_row <= 2) {
                if (!undo_held) {
                    CALL(DeckTable_ClearPicked, self);
                    drop_pickup(self);
                } else if (self->held) {
                    SELECTED->picked = 1;
                    drop_pickup(self);
                }
            }
        }
    }
    if (cancel_held) {
        drop_pickup(self);
        self->show_details = 0;
        CALL(DeckTable_ClearPicked, self);
    }

    if (!DeckTable_CardsMoving && !self->anim_state) {
        if ((uint8_t)KEY(KEY_CONFIRM) && over_tile) {
            if (((CardTile *)item->obj)->base.active) mark_seen((CardTile *)item->obj);
            int target = -1;
            if ((uint8_t)PRESSED(KEY_LEFT)) target = 0;
            if ((uint8_t)PRESSED(KEY_UP)) target = 1;
            if ((uint8_t)PRESSED(KEY_RIGHT)) target = 2;
            int go = 1;
            if ((uint8_t)PRESSED(KEY_DOWN)) target = DECK_ROW_TRUNK;
            else if (target == -1) go = 0;
            if (go) {
                self->source = hit_index;
                self->source_row = hit_row;
                if (hit_row != 3 || (((CardTile *)item->obj)->base.active && ((CardTile *)item->obj)->copies))
                    CALL(DeckTable_MovePicked, self, &target, &chosen, &state, (uint8_t)shift_held);
                CALL(DeckTable_ClearPicked, self);
            }
        } else {
            CALL(DeckTable_HandleKeys, self);
        }
    }

    if (second) {
        if (over_tile && (CardTile *)item->obj == SELECTED) self->show_details ^= 1;
        if (!self->show_details) drop_pickup(self);
        DeckTable_Dragging = 0;
        CALL(DeckTable_DropTrunkCard, self, DECK_ROW_TRUNK);
        self->select_box.state = 3;
        self->unknown_1bc = 0xa;
    }

    if (cancel || (uint8_t)PRESSED(0x1a)) {
        uint32_t menu = DialogList_Current;
        if (!FIELD(uint32_t, menu, 0x14) || !((FIELD(uint32_t, menu, 0x18) - FIELD(uint32_t, menu, 0x14)) & 0xfffffff0)) {
            if (!DeckTable_CardsMoving) {
                if (!self->held && !DeckTable_Dragging && !self->dialog.obj && !self->select_box.state) {
                    uint32_t made = CALL(WindowStack_Open, menu, 5, 0x190, 0x12c);
                    SharedRef *link = &self->dialog;
                    VCALL(link, 4);
                    link->obj = (void *)made;
                    link->prev = 0;
                    link->next = 0;
                } else {
                    drop_pickup(self);
                    DeckTable_Dragging = 0;
                    CALL(DeckTable_ClearPicked, self);
                    self->select_box.state = 3;
                    self->show_details = 0;
                }
            }
        }
    }

    if (FIELD(uint32_t, Keyboard_Object, 0x11c) == 2 && !second && !other && !click && !cancel)
        CALL(DeckTable_TypeToFind, self);

    /* the four search boxes get their text back after 15 frames */
    for (int k = 0; k < 4; k++) {
        TypeAhead *ahead = &self->type_ahead[k];
        uint32_t age = (ahead->unknown_00 + 1) & 0xff;
        ahead->unknown_00 = age;
        if ((int)age <= 0xf) continue;
        uint32_t len = __builtin_strlen((char *)ADDR(String_Blank));
        if ((uint8_t)CALL(String_Reserve, &ahead->typed, len, 1)) {
            char *text = ahead->typed.text;
            for (uint32_t c = 0; c < len; c++) text[c] = ((char *)ADDR(String_Blank))[c];
            text = ahead->typed.text;
            ahead->typed.length = len;
            text[len] = 0;
        }
    }

    int drop_row = CALL(DeckTable_RowAt, self, x, y);
    if (chosen) {
        if (self->drag_row != drop_row) {
            uint32_t count = CALL(DeckTable_CountPickedInRow, self, self->source_row);
            int src = self->source_row;
            Vector *tiles = ROW(src);
            /* whether what is dragged is refused there */
            uint8_t refused = cancel_held;
            for (SharedRef *at = TILES(tiles); at != (SharedRef *)tiles->last; at++) {
                CardTile *card = (CardTile *)at->obj;
                if (card->picked || DeckTable_PointedTile == card) {
                    refused = !(drop_row != src
                                && (uint8_t)CALL(DeckTable_HasRoom, self, drop_row, count)
                                && (uint8_t)CALL(DeckTable_CanMoveCard, self,
                                                 ((CardTile *)at->obj)->card, self->source_row, drop_row));
                    break;
                }
            }
            if (self->mode == 1) {
                int fits = 0;
                if (drop_row != DECK_ROW_TRUNK) {
                    int sum = (drop_row ? 1 : -1) * (int)count + FIELD(int32_t, self->side_counter.obj, 0x9c);
                    fits = sum <= 0xf && sum >= -0xf;
                }
                refused |= !fits;
            }
            state = refused && drop_row != self->source_row ? 2 : 1;
            self->drag_row = drop_row;
        }
    } else {
        state = 1;
    }

    if (!cancel && !click && !other) {
        if (!second && !DeckTable_CardsMoving && !self->anim_state && self->held && undo_held) {
            uint32_t pad = CALL(KeyBindings_GetDevice, Keys_Object, 0);
            if ((uint8_t)VCALL(pad, PAD_IS_PRESSED, 0x1e)) {
                Vector *tiles = ROW(self->selected_row);
                for (int k = 0; k < row_count(tiles); k++) ((CardTile *)TILES(tiles)[k].obj)->picked = 1;
                SELECTED->picked = 1;
                self->select_box.state = 3;
                self->show_details = 0;
                drop_pickup(self);
            }
        }
    }
    if (second) {
        int src = self->source_row;
        if (src != -1 && src != drop_row) {
            if (drop_row != -1
                && (((uint8_t)shift_held && src == DECK_ROW_TRUNK && self->held
                     && ((CardTile *)TILES(ROW(DECK_ROW_TRUNK))[self->source].obj)->copies)
                    || chosen)) {
                CALL(DeckTable_MovePicked, self, &drop_row, &chosen, &state, (uint8_t)shift_held);
                self->show_details = 0;
                if (self->source_row == DECK_ROW_TRUNK) DeckTable_PointedTile = 0;
            }
            self->unknown_1bc = 0xa;
        }
    }

    if (state == 1 || state == 2) {
        uint32_t shown = Pointer_Object;
        FIELD(uint32_t, shown, 0x108) = state == 2 ? 0xd : 0;
        FIELD(uint8_t, shown, 0x10c) = 1;
    }
    CALL(DeckTable_StepAnimation, self);
    DeckTable_CardsMoving = 0;
    for (int k = 0; k < 8; k++) {
        uint32_t value = self->totals[k], text[4];
        CALL(String_Construct, text, STR(0x5ec3c0, "%02d"), &cancel_held);
        CALL(Label_SetNumber, &self->counts[k], text[0], text[1], text[2], text[3], value);
    }
    for (int k = 0; k < row_count(ROW(DECK_ROW_TRUNK)); k++) {
        if (k < row_count(&self->shown[DECK_ROW_TRUNK])) {
            CardTile *card = (CardTile *)TILES(ROW(DECK_ROW_TRUNK))[k].obj;
            if (card->base.active && !(GAME_VAR(uint16_t, ADDR(Trunk_Cards) + (int)card->card * 2) & 0x4000))
                CALL(DeckTable_ShowNewBadge, self, k);
            else
                CALL(DeckTable_HideNewBadge, self, k);
        } else {
            CALL(DeckTable_HideNewBadge, self, k);
        }
        void *badge = ((SharedRef *)self->badges.first)[k].obj;
        if (badge) {
            NewBadge_Picture = FIELD(uint32_t, badge, 0x38);
            NewBadge_Frame = FIELD(uint32_t, badge, 0x30);
            NewBadge_PictureInfo = FIELD(uint32_t, badge, 0x44);
        }
    }
    FIELD(int32_t, &self->select_box, 0x158) = self->columns;
    CALL(SelectBox_Update, &self->select_box);
    CALL(DeckTable_RemoveArrived, &self->flying);
    return 0;
}

/* classifies a position: 3 if x is past the limit, -1 if x is too small, else 0/1/2 by y thresholds */
GAME_FN(0x46a880, THISCALL, int32_t, DeckTable_RowAt, (uint32_t self, int32_t x, int32_t y)) {
    DeckTable *table = (DeckTable *)self;
    int32_t limit = TrunkPanel_SlideX + 0x2a8;
    if (table->mode == 1) {
        limit = 0x2a8;
    }
    if (x > limit) {
        return 3;
    }
    if (x < 0xd9) {
        return -1;
    }
    if (y < 0x187) {
        return 0;
    }
    return (y > 0x1f3) + 1;
}
