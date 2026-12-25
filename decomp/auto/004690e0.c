#include "../decomp.h"

/* a card on screen: +4 face up, +8 number across the rows, +0xc its height in the pile, +0x18 kind of place,
 * +0x44 picked out, +0x4c, +0x50 card id */
typedef struct { uint32_t first, obj, x, y; } Item_4690e0;
typedef struct { uint32_t pad; Item_4690e0 *first, *end, *cap; } Row_4690e0;

#define ROW(p) ((Row_4690e0 *)(self + 0x20) + (p))
#define OBJ(a) FIELD(uint8_t *, self, a)
#define HELD OBJ(0xbf4)
#define SEL GAME_VAR(uint8_t *, ADDR(DeckTable_SelectedTile))
#define LAST GAME_VAR(uint8_t *, ADDR(DeckTable_PointedTile))
#define CHOSEN DeckTable_Dragging
#define BUSY DeckTable_CardsMoving
#define KEY(k) CALL(Keys_IsHeld, (uint32_t)Keys_Object, k)
#define PRESSED(b) CALL(Keys_IsPressed, (uint32_t)Keys_Object, b)

static int count_4690e0(Row_4690e0 *row)
{
    return row->first ? (int)((uint8_t *)row->end - (uint8_t *)row->first) >> 4 : 0;
}

static void drop_4690e0(uint8_t *self)
{
    SEL = 0;
    HELD = 0;
    self[0x208] = 0;
}

static void mark_seen_4690e0(uint8_t *card)
{
    GAME_VAR(uint8_t, 0xa53ccd + FIELD(int, card, 0x50) * 2) |= 0x40;
}

/* the duel screen's controls for one frame: reads mouse and keys, picks up, puts down and points at cards */
GAME_FN(0x4690e0, THISCALL, uint32_t, DeckTable_Update, (uint8_t *self))
{
    if (FIELD(uint32_t, self, 0xa4c)) return 0;
    uint32_t input = (uint32_t)Mouse_Object;
    uint32_t state = 0;
    uint8_t click, cancel, second, other, found = 0, on_selected = 0, was_chosen = 0;
    int x, y;
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, input, 0), 0x14), input, &click, &cancel);
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, input, 0), 0x30), input, &second, &other);
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, input, 0), 4), input, &x, &y);
    uint32_t key15 = KEY(0x15);
    uint8_t key16 = KEY(0x16), key14 = KEY(0x14);
    int hit = CALL(DeckTable_RowAt, self, x, y);
    if (!HELD) LAST = 0;

    if (!BUSY && (uint8_t)KEY(0x16)) {
        uint32_t pad = CALL(KeyBindings_GetDevice, (uint32_t)Keys_Object, 0);
        if ((uint8_t)CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, pad, 0), 0xc), pad, 0x2c)) {
            uint32_t way = KEY(0x15);
            CALL(DeckTable_UndoOrRedo, self, way);
        } else {
            pad = CALL(KeyBindings_GetDevice, (uint32_t)Keys_Object, 0);
            if ((uint8_t)CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, pad, 0), 0xc), pad, 0x15))
                CALL(DeckTable_UndoOrRedo, self, 1);
        }
    }

    /* drop the cards that are gone, number the rest, and find the one under the mouse */
    Item_4690e0 *item;
    int row, i, found_row, found_i;
    for (int p = 0, n = 1; p < 4; p++, n = 1) {
        Row_4690e0 *r = ROW(p);
        for (i = 0; i < count_4690e0(r); i++) {
            Item_4690e0 *at = &r->first[i];
            uint8_t *card = (uint8_t *)at->obj;
            if (card[0x1c]) {
                CALL(Vector_AssignRefs, at + 1, r->end, at);
                CALL(Vector_DestroyRefs, r->end - 1, r->end);
                r->end--;
                continue;
            }
            if (!on_selected && (uint8_t)CALL(CardTile_HitTest, card, x, y)) {
                item = &r->first[i];
                found = 1;
                on_selected = SEL == (uint8_t *)item->obj;
                was_chosen = CHOSEN;
                found_i = i;
                found_row = p;
            }
            if (p != 3) FIELD(uint32_t, r->first[i].obj, 0xc) = n;
            else FIELD(uint32_t, ROW(3)->first[i].obj, 0xc) = n + 0x7d4;
            n++;
        }
    }
    if (!was_chosen && found && !HELD) {
        uint8_t *card = (uint8_t *)item->obj;
        DeckTable_ShowPointed = 1;
        LAST = card;
    }

    uint8_t chosen = CHOSEN, took = 0;
    if (click && !BUSY && !FIELD(uint32_t, self, 0x1ac)) {
        if (found && FIELD(uint8_t, item->obj, 4)) {
            mark_seen_4690e0((uint8_t *)item->obj);
            if (FIELD(int, self, 0xbdc) != hit) CALL(DeckTable_ClearPicked, self);
            if (!key16) FIELD(int, self, 0xbdc) = hit;
            if (found_row != 3) {
                if (!(uint8_t)key15 && !key16) CHOSEN = 1;
            } else {
                if (FIELD(uint32_t, item->obj, 0x4c) && !(uint8_t)key15) CHOSEN = 1;
                uint32_t card = item->obj;
                uint8_t few = FIELD(int, card, 0x4c) < 2;
                CALL(DeckTable_PickUpTrunkCard, self, 3, FIELD(uint32_t, card, 0x50), found_i, few);
            }
            FIELD(int, self, 0x204) = found_row;
            FIELD(int, self, 0x1bc) = 2;
            FIELD(int, self, 0x200) = found_i;
            if (!(uint8_t)key15 && !key16 && (uint8_t *)item->obj == LAST && !CALL(DeckTable_CountPicked, self) && !HELD) {
                uint8_t *card = (uint8_t *)item->obj;
                SEL = card;
                HELD = card;
                self[0x208] = 1;
                took = 1;
                CALL(DeckTable_SetSelection, self, FIELD(uint32_t, self, 0x204), item);
            }
            uint8_t *held = HELD;
            if ((uint8_t *)item->obj != held) self[0xbf0] = 0;

            if ((uint8_t)key15 && FIELD(int, self, 0x204) != 3) {
                if (!chosen) {
                    int extend;
                    if (held && (uint8_t *)item->obj != held && FIELD(int, item->obj, 0x18) == FIELD(int, held, 0x18)) extend = 1;
                    else extend = FIELD(int, self, 0x1a0) != -1 && !held;
                    if (extend && FIELD(int, item->obj, 0x18) != 3) {
                        for (int k = 0; k < count_4690e0(ROW(FIELD(int, self, 0x204))); k++)
                            FIELD(uint32_t, ROW(FIELD(int, self, 0x204))->first[k].obj, 0x44) = 0;
                        /* pick out everything between the last one and this one */
                        Row_4690e0 *r = ROW(found_row);
                        uint32_t card = item->obj;
                        Item_4690e0 *begin = r->first, *from = &begin[FIELD(int, self, 0x1a0)], *at;
                        int step = 0, span = 0;
                        for (at = from;; at++, span++) {
                            if (at->obj == card) { step = 1; break; }
                            if (at == r->end) {
                                for (at = from, span = 0;; at--, span++) {
                                    if (at->obj == card) { step = -1; break; }
                                    if (at == begin) break;
                                }
                                break;
                            }
                        }
                        if (step && span + 1 > 0)
                            for (int k = span + 1; k; k--, from += step) FIELD(uint32_t, from->obj, 0x44) = 1;
                    }
                }
                if (HELD && !took) {
                    FIELD(uint32_t, SEL, 0x44) = 1;
                    drop_4690e0(self);
                }
            } else {
                int moved = 0;
                if (key16 && FIELD(int, self, 0x204) != 3) {
                    if (!chosen && FIELD(int, item->obj, 0x18) != 3 && FIELD(int, self, 0xbdc) == FIELD(int, item->obj, 0x18)) {
                        if (held && !took) {
                            FIELD(uint32_t, SEL, 0x44) = 1;
                            drop_4690e0(self);
                        }
                        uint8_t *card = (uint8_t *)item->obj;
                        FIELD(uint32_t, card, 0x44) ^= 1;
                        CHOSEN = 0;
                        moved = 1;
                    }
                } else if (!chosen && SEL != (uint8_t *)item->obj && !FIELD(uint32_t, item->obj, 0x44)) {
                    CALL(DeckTable_ClearPicked, self);
                    uint8_t *card = (uint8_t *)item->obj;
                    SEL = card;
                    HELD = card;
                    self[0x208] = 1;
                    LAST = (uint8_t *)item->obj;
                    DeckTable_ShowPointed = 1;
                    FIELD(int, self, 0x200) = found_i;
                    FIELD(int, self, 0x204) = found_row;
                    CALL(DeckTable_SetSelection, self, found_row, item);
                    moved = 1;
                }
                if (moved) {
                    uint32_t kind = FIELD(uint32_t, self, 0x8ec);
                    if (kind == 0) {
                        uint32_t sound = DeckEdit_Current + 0xa0;
                        uint32_t card = FIELD(uint32_t, item->obj, 0x50);
                        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, sound, 0), 0x24), sound, card);
                    } else if (kind == 1) {
                        uint32_t sound = (uint32_t)SideDeck_Current + 0xa0;
                        uint32_t card = FIELD(uint32_t, item->obj, 0x50);
                        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, sound, 0), 0x24), sound, card);
                    }
                }
            }

            uint32_t over = FIELD(uint32_t, self, 0x1a8), at = FIELD(uint32_t, self, 0x1a0);
            if (over != 3) {
                FIELD(uint32_t, self, 4) = 1;
                FIELD(uint32_t, self, 0xc) = at;
                FIELD(uint32_t, self, 0x1c) = over;
            } else {
                FIELD(uint32_t, self, 4) = 2;
                FIELD(uint32_t, self, 0x10) = at;
            }
        } else {
            if (hit != 3) {
                FIELD(uint32_t, self, 0xa78) = 1;
                if (!key16) FIELD(int, self, 0xbdc) = hit;
            }
            self[0xbf0] = 0;
            if (hit >= 0 && hit <= 2) {
                if (!key16) {
                    CALL(DeckTable_ClearPicked, self);
                    SEL = 0;
                    HELD = 0;
                    self[0x208] = 0;
                } else if (HELD) {
                    FIELD(uint32_t, SEL, 0x44) = 1;
                    drop_4690e0(self);
                }
            }
        }
    }
    if (key14) {
        SEL = 0;
        HELD = 0;
        self[0x208] = 0;
        self[0xbf0] = 0;
        CALL(DeckTable_ClearPicked, self);
    }

    if (!BUSY && !FIELD(uint32_t, self, 0x1ac)) {
        if ((uint8_t)KEY(6) && found) {
            if (FIELD(uint8_t, item->obj, 4)) mark_seen_4690e0((uint8_t *)item->obj);
            int target = -1;
            if ((uint8_t)PRESSED(3)) target = 0;
            if ((uint8_t)PRESSED(1)) target = 1;
            if ((uint8_t)PRESSED(4)) target = 2;
            int go = 1;
            if ((uint8_t)PRESSED(2)) target = 3;
            else if (target == -1) go = 0;
            if (go) {
                FIELD(int, self, 0x200) = found_i;
                FIELD(int, self, 0x204) = found_row;
                if (found_row != 3 || (FIELD(uint8_t, item->obj, 4) && FIELD(uint32_t, item->obj, 0x4c)))
                    CALL(DeckTable_MovePicked, self, &target, &chosen, &state, (uint8_t)key15);
                CALL(DeckTable_ClearPicked, self);
            }
        } else {
            CALL(DeckTable_HandleKeys, self);
        }
    }

    if (second) {
        if (found && (uint8_t *)item->obj == SEL) self[0xbf0] ^= 1;
        if (!self[0xbf0]) drop_4690e0(self);
        CHOSEN = 0;
        CALL(DeckTable_DropTrunkCard, self, 3);
        FIELD(uint32_t, self, 0xa78) = 3;
        FIELD(uint32_t, self, 0x1bc) = 0xa;
    }

    if (cancel || (uint8_t)PRESSED(0x1a)) {
        uint32_t menu = DialogList_Current;
        if (!FIELD(uint32_t, menu, 0x14) || !((FIELD(uint32_t, menu, 0x18) - FIELD(uint32_t, menu, 0x14)) & 0xfffffff0)) {
            if (!BUSY) {
                if (!HELD && !CHOSEN && !FIELD(uint32_t, self, 0xa4c) && !FIELD(uint32_t, self, 0xa78)) {
                    uint32_t made = CALL(WindowStack_Open, menu, 5, 0x190, 0x12c);
                    uint8_t *link = self + 0xa48;
                    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, link, 0), 4), link);
                    FIELD(uint32_t, link, 4) = made;
                    FIELD(uint32_t, link, 0xc) = 0;
                    FIELD(uint32_t, link, 8) = 0;
                } else {
                    drop_4690e0(self);
                    CHOSEN = 0;
                    CALL(DeckTable_ClearPicked, self);
                    FIELD(uint32_t, self, 0xa78) = 3;
                    self[0xbf0] = 0;
                }
            }
        }
    }

    if (FIELD(uint32_t, (uint32_t)Keyboard_Object, 0x11c) == 2 && !second && !other && !click && !cancel)
        CALL(DeckTable_TypeToFind, self);

    /* the four labels get their text back after 15 frames */
    for (int k = 0; k < 4; k++) {
        uint8_t *label = self + 0x8fc + k * 0x1c;
        uint32_t age = (FIELD(uint32_t, label, -8) + 1) & 0xff;
        FIELD(uint32_t, label, -8) = age;
        if ((int)age <= 0xf) continue;
        uint32_t len = __builtin_strlen((char *)ADDR(String_Blank));
        if ((uint8_t)CALL(String_Reserve, label - 4, len, 1)) {
            char *text = FIELD(char *, label, 0);
            for (uint32_t c = 0; c < len; c++) text[c] = ((char *)ADDR(String_Blank))[c];
            text = FIELD(char *, label, 0);
            FIELD(uint32_t, label, 4) = len;
            text[len] = 0;
        }
    }

    int now = CALL(DeckTable_RowAt, self, x, y);
    if (chosen) {
        if (FIELD(int, self, 0x8f0) != now) {
            uint32_t n = CALL(DeckTable_CountPickedInRow, self, FIELD(uint32_t, self, 0x204));
            int src = FIELD(int, self, 0x204);
            Row_4690e0 *r = ROW(src);
            /* whether what is dragged is refused there */
            uint8_t refused = key14;
            for (Item_4690e0 *at = r->first; at != r->end; at++) {
                uint8_t *card = (uint8_t *)at->obj;
                if (FIELD(uint32_t, card, 0x44) || LAST == card) {
                    refused = !(now != src && (uint8_t)CALL(DeckTable_HasRoom, self, now, n)
                                && (uint8_t)CALL(DeckTable_CanMoveCard, self, FIELD(uint32_t, at->obj, 0x50), FIELD(uint32_t, self, 0x204), now));
                    break;
                }
            }
            if (FIELD(uint32_t, self, 0x8ec) == 1) {
                int fits = 0;
                if (now != 3) {
                    int sum = (now ? 1 : -1) * (int)n + FIELD(int, OBJ(0xa5c), 0x9c);
                    fits = sum <= 0xf && sum >= -0xf;
                }
                refused |= !fits;
            }
            state = refused && now != FIELD(int, self, 0x204) ? 2 : 1;
            FIELD(int, self, 0x8f0) = now;
        }
    } else {
        state = 1;
    }

    if (!cancel && !click && !other) {
        if (!second && !BUSY && !FIELD(uint32_t, self, 0x1ac) && HELD && key16) {
            uint32_t pad = CALL(KeyBindings_GetDevice, (uint32_t)Keys_Object, 0);
            if ((uint8_t)CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, pad, 0), 0xc), pad, 0x1e)) {
                Row_4690e0 *r = ROW(FIELD(uint32_t, self, 0x1a8));
                for (int k = 0; k < count_4690e0(r); k++) FIELD(uint32_t, r->first[k].obj, 0x44) = 1;
                FIELD(uint32_t, SEL, 0x44) = 1;
                FIELD(uint32_t, self, 0xa78) = 3;
                self[0xbf0] = 0;
                drop_4690e0(self);
            }
        }
    }
    if (second) {
        int src = FIELD(int, self, 0x204);
        if (src != -1 && src != now) {
            if (now != -1
                && (((uint8_t)key15 && src == 3 && HELD && FIELD(uint32_t, ROW(3)->first[FIELD(int, self, 0x200)].obj, 0x4c))
                    || chosen)) {
                CALL(DeckTable_MovePicked, self, &now, &chosen, &state, (uint8_t)key15);
                self[0xbf0] = 0;
                if (FIELD(uint32_t, self, 0x204) == 3) LAST = 0;
            }
            FIELD(uint32_t, self, 0x1bc) = 0xa;
        }
    }

    if (state == 1 || state == 2) {
        uint32_t shown = Pointer_Object;
        FIELD(uint32_t, shown, 0x108) = state == 2 ? 0xd : 0;
        FIELD(uint8_t, shown, 0x10c) = 1;
    }
    CALL(DeckTable_StepAnimation, self);
    BUSY = 0;
    uint8_t *piece = self + 0x20c;
    for (int k = 0; k < 8; k++, piece += 0xd8) {
        uint32_t value = FIELD(uint32_t, self, 0x8cc + k * 4), text[4];
        CALL(String_Construct, text, STR(0x5ec3c0, "%02d"), &key14);
        CALL(Label_SetNumber, piece, text[0], text[1], text[2], text[3], value);
    }
    for (int k = 0; k < count_4690e0(ROW(3)); k++) {
        if (k < count_4690e0((Row_4690e0 *)(self + 0xe0))) {
            uint32_t card = ROW(3)->first[k].obj;
            if (FIELD(uint8_t, card, 4) && !(GAME_VAR(uint16_t, ADDR(Trunk_Cards) + FIELD(int, card, 0x50) * 2) & 0x4000))
                CALL(DeckTable_ShowNewBadge, self, k);
            else CALL(DeckTable_HideNewBadge, self, k);
        } else CALL(DeckTable_HideNewBadge, self, k);
        uint32_t big = FIELD(Item_4690e0 *, self, 0xa6c)[k].obj;
        if (big) {
            GAME_VAR(uint32_t, 0x5ebf14) = FIELD(uint32_t, big, 0x38);
            NewBadge_Frame = FIELD(uint32_t, big, 0x30);
            GAME_VAR(uint32_t, 0x5ebf18) = FIELD(uint32_t, big, 0x44);
        }
    }
    FIELD(uint32_t, self, 0xbd0) = FIELD(uint32_t, self, 0x1b4);
    CALL(SelectBox_Update, self + 0xa78);
    CALL(DeckTable_RemoveArrived, self + 0xbe0);
    return 0;
}
