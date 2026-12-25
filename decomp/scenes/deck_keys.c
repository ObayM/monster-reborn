/* Keyboard control of the deck editor */
#include "../types/card_tile.h"
#include "../types/keys.h"
#include "../pictures.h"
#include "../types/side_deck.h"
#include "../types/trunk_panel.h"

/* moves the keyboard to the next area, wrapping to the first one in places it must not reach */
GAME_FN(0x467a50, THISCALL, void, DeckTable_NextArea, (DeckTable *self)) {
    int32_t area = (self->cursor_area + 1) % 5;
    self->cursor_area = area;
    if ((self->mode == 1 && area == 2) || (TrunkPanel_SlideX == 0 && area == 4)) {
        self->cursor_area = 0;
    }
}

/* moves the keyboard to the previous area, wrapping around and skipping closed ones */
GAME_FN(0x467a90, THISCALL, void, DeckTable_PrevArea, (DeckTable *self)) {
    int32_t area = self->cursor_area;
    self->cursor_area = area - 1;
    if (area == 0) {
        self->cursor_area = 4;
    }
    if (self->mode == 1 && self->cursor_area == 0) {
        self->cursor_area = 1;
    }
    if (TrunkPanel_SlideX == 0 && self->cursor_area == 4) {
        self->cursor_area = 3;
    }
}

static uint8_t DeckKeys_Pressed(int32_t action)
{
    return (uint8_t)CALL(Keys_IsPressed, Keys_Object, action);
}

static uint8_t DeckKeys_Held(int32_t action)
{
    return (uint8_t)CALL(Keys_IsHeld, Keys_Object, action);
}

static int32_t Row_Count(const Vector *vector)
{
    uint8_t *first = vector->first;

    if (first == NULL) return 0;
    return (int32_t)(vector->last - first) >> 4;
}

static int32_t Row_HasEntries(const Vector *vector)
{
    uint8_t *first = vector->first;

    if (first == NULL) return 0;
    return ((uint32_t)(vector->last - first) & 0xfffffff0u) != 0;
}

/* read as a number, a typed load compiles differently */
static DeckTable *Deck_Current(void) { return (DeckTable *)GAME_VAR(uint32_t, ADDR(DeckTable_Current)); }

static uint32_t CursorArea(uint32_t table) { return *(uint32_t *)(table + offsetof(DeckTable, cursor_area)); }

#define CURSOR_AT(table) ((table)->cursor[(table)->cursor_area])

/* Moves the deck editor's cursor with the keys and glides the mouse pointer to the new spot. */
GAME_FN(0x467ae0, THISCALL, uint32_t, DeckTable_HandleKeys, (DeckTable *self)) {
    uint32_t me = (uint32_t)self;
    uint32_t shift = 0, changed = 0;
    uint8_t repeat = 0;
    int32_t direction = 0;
    int32_t x, y, width, height;
    int32_t button_x, button_y, picture_height, picture_width;
    uint32_t obj, i;

    if (DeckKeys_Held(KEY_SHIFT)) shift = 1;
    if (DeckKeys_Pressed(0x13)) {
        if (shift == 0) {
            CALL(DeckTable_NextArea, self);
            direction = 1;
        } else {
            CALL(DeckTable_PrevArea, self);
            direction = -1;
        }
        changed = 1;
    }
    if (DeckKeys_Pressed(0x1d)) {
        CALL(DeckTable_NextArea, self);
        changed = 1;
    } else if (DeckKeys_Pressed(0x1b)) {
        CALL(DeckTable_PrevArea, self);
        changed = 1;
    }
    if (DeckKeys_Pressed(0x19)) {
        if (self->cursor_area == 4) self->cursor_area = 1;
        CALL(TrunkPanel_Toggle, TrunkPanel_Current);
    }
    if (Keys_Object->idle_frames == 0)
        self->key_repeat = (self->key_repeat + 1) & 0xff;
    else
        self->key_repeat = 0;
    if (self->key_repeat > 0xc) {
        repeat = 1;
        self->key_repeat = 9;
    }

top:
    switch (CursorArea(me)) {
    case 0: {
        uint32_t base;

        if (DeckKeys_Pressed(KEY_RIGHT) || DeckKeys_Pressed(KEY_DOWN)
                || (repeat && (DeckKeys_Held(KEY_RIGHT) || DeckKeys_Held(KEY_DOWN)))) {
            changed = 1;
            CURSOR_AT(self) = CURSOR_AT(self) + 1;
            CURSOR_AT(self) = CURSOR_AT(self) % 3;
        }
        if (DeckKeys_Pressed(KEY_UP) || DeckKeys_Pressed(KEY_LEFT)
                || (repeat && (DeckKeys_Held(KEY_UP) || DeckKeys_Held(KEY_LEFT)))) {
            uint32_t previous = CURSOR_AT(self);

            CURSOR_AT(self) = previous - 1;
            if (previous == 0) CURSOR_AT(self) = 2;
        } else if (!changed) {
            return 0;
        }

        if (self->mode == 1) {
            base = GAME_VAR(uint32_t, ADDR(SideDeck_Current)) + offsetof(SideDeck, back);
        } else {
            uint32_t choice = self->cursor[0];


            if (choice == 0) base = DeckEdit_Current + 0x6040;
            else if (choice == 1) base = DeckEdit_Current + 0x6108;
            else if (choice == 2) base = DeckEdit_Current + 0x5f78;
            else return 0;
        }
        obj = CALL(ImageList_Get, &((Button *)base)->pictures.list, 0);
        VCALL(obj, SURFACE_GET_SIZE, &width, &height);
        x = ((Button *)base)->x + width / 2;
        y = ((Button *)base)->y + height / 2;
        CALL(PointerGlide_Start, Pointer_Object, x, y);
        return 0;
    }
    case 1: {
        int32_t previous_row = self->cursor_row;
        int32_t previous_cursor = self->cursor[1];

        if (Row_Count(&self->rows[previous_row]) != 0) {
            if (DeckKeys_Pressed(KEY_RIGHT) || (repeat && DeckKeys_Held(KEY_RIGHT))) {
                CURSOR_AT(self) = CURSOR_AT(self) + 1;
                int32_t count = Row_Count(&Deck_Current()->rows[self->cursor_row]);
                changed = 1;
                CURSOR_AT(self) = CURSOR_AT(self) % (uint32_t)count;
            }
            if (DeckKeys_Pressed(KEY_LEFT) || (repeat && DeckKeys_Held(KEY_LEFT))) {
                uint32_t previous = CURSOR_AT(self);

                CURSOR_AT(self) = previous - 1;
                if (previous == 0) {
                    int32_t count = Row_Count(&Deck_Current()->rows[self->cursor_row]);

                    CURSOR_AT(self) = count - 1;
                }
                changed = 1;
            }
        }
        if (DeckKeys_Pressed(KEY_UP) || (repeat && DeckKeys_Held(KEY_UP))) {
            CURSOR_AT(self) = CURSOR_AT(self) - self->columns;
            if (CURSOR_AT(self) < 0) {
                self->cursor_row = (self->cursor_row + 2) % 3;
                CURSOR_AT(self) = 0;
            }
            for (i = 0; i < 3; i++) {
                if (Row_HasEntries(&Deck_Current()->rows[self->cursor_row])) break;
                self->cursor_row = (self->cursor_row + 2) % 3;
            }
            if (i != 3) changed = 1;
        }
        {
            int moved = 0;

            if (DeckKeys_Pressed(KEY_DOWN) || (repeat && DeckKeys_Held(KEY_DOWN))) {
                CURSOR_AT(self) = CURSOR_AT(self) + self->columns;
                if (!(CURSOR_AT(self) < Row_Count(&Deck_Current()->rows[self->cursor_row]))) {
                    self->cursor_row = (self->cursor_row + 1) % 3;
                    CURSOR_AT(self) = 0;
                }
                for (i = 0; i < 3; i++) {
                    if (Row_HasEntries(&Deck_Current()->rows[self->cursor_row])) break;
                    self->cursor_row = (self->cursor_row + 1) % 3;
                }
                if (i != 3) {
                    changed = 1;
                    moved = 1;
                }
            }
            if (!moved && !changed) return 0;
        }

        for (i = 0; i < 3; i++) {
            if (Row_HasEntries(&Deck_Current()->rows[self->cursor_row])) break;
            self->cursor_row = (self->cursor_row + 1) % 3;
        }
        if (i == 3) {
            if (direction == -1) CALL(DeckTable_PrevArea, self);
            else if (direction == 1) CALL(DeckTable_NextArea, self);
            goto top;
        }
        if (previous_cursor < 0) return 0;
        {
            int32_t row = self->cursor_row;
            DeckTable *table = Deck_Current();
            const Vector *cards = (const Vector *)table + (row + 2);    /* that is &table->rows[row] */
            CardTile *tile;
            int32_t selected;
            if (cards->first == 0) return 0;
            if ((uint32_t)previous_cursor >= (uint32_t)((int32_t)(cards->last - cards->first) >> 4)) return 0;
            tile = (CardTile *)((SharedRef *)table->rows[row].first)[previous_cursor].obj;
            if (shift != 0 && previous_row == row && previous_cursor != CURSOR_AT(self) && tile != 0) {
                tile->picked = tile->picked == 0;
                table = Deck_Current();
            }
            selected = CURSOR_AT(self);
            tile = (CardTile *)((SharedRef *)table->rows[self->cursor_row].first)[selected].obj;
            if (tile == 0) return 0;
            if (selected < 0) return 0;
            int32_t turn = tile->turn;
            int32_t tile_x = tile->x;
            int32_t tile_y = tile->y;
            uint32_t index = turn > 0x7f ? tile->sprite.card : 0;
            obj = CALL(ImageList_Get, GAME_VAR(uint32_t, ADDR(CardArt_MiniList)), index);
            VCALL(obj, SURFACE_GET_SIZE, &width, &height);
            x = tile_x - width / 2 + 2;
            y = height / 2 + tile_y - 2;
            CALL(PointerGlide_Start, Pointer_Object, x, y);
            return 0;
        }
    }
    case 2: {
        uint32_t current;

        if ((DeckKeys_Pressed(KEY_RIGHT) || (repeat && DeckKeys_Held(KEY_RIGHT))
                || DeckKeys_Pressed(0x18)) && TrunkPanel_Current->scroll.enabled) {
            TrunkPanel *trunk = TrunkPanel_Current;
            int32_t value = trunk->scroll.value + trunk->scroll.page;
            int32_t maximum = trunk->scroll.max;

            if (value >= maximum) value = maximum;
            trunk->scroll.value = value;
        }
        if ((DeckKeys_Pressed(KEY_LEFT) || (repeat && DeckKeys_Held(KEY_LEFT))
                || DeckKeys_Pressed(0x17)) && TrunkPanel_Current->scroll.enabled) {
            TrunkPanel *trunk = TrunkPanel_Current;
            int32_t value = trunk->scroll.value - trunk->scroll.page;
            int32_t minimum = trunk->scroll.min;

            if (value <= minimum) value = minimum;
            trunk->scroll.value = value;
        }
        if (DeckKeys_Pressed(KEY_DOWN) || (repeat && DeckKeys_Held(KEY_DOWN))) {
            CURSOR_AT(self) = CURSOR_AT(self) + 1;
            if (CURSOR_AT(self) == 10) {
                TrunkPanel *trunk;

                CURSOR_AT(self) = 9;
                trunk = TrunkPanel_Current;
                if (trunk->scroll.enabled) {
                    int32_t value = trunk->scroll.value;
                    int32_t maximum = trunk->scroll.max;

                    trunk->scroll.value = value + (value < maximum);
                }
            }
            changed = 1;
        }
        if (DeckKeys_Pressed(KEY_UP) || (repeat && DeckKeys_Held(KEY_UP))) {
            uint32_t previous = CURSOR_AT(self);

            CURSOR_AT(self) = previous - 1;
            if (previous == 0) {
                TrunkPanel *trunk;

                CURSOR_AT(self) = 0;
                trunk = TrunkPanel_Current;
                if (trunk->scroll.enabled) {
                    int32_t value = trunk->scroll.value;
                    int32_t minimum = trunk->scroll.min;

                    trunk->scroll.value = value - (value > minimum);
                }
            }
        } else if (!changed) {
            return 0;
        }
        current = CURSOR_AT(self);
        x = (int32_t)((uint32_t)TrunkPanel_SlideX + (uint32_t)DeckTable_ListOriginX + 0x14);
        y = (int32_t)((uint32_t)DeckTable_OriginY + current * 55 + 0x1c);
        goto finish;
    }
    case 3: {
        int32_t slot = 0;
        TrunkPanel *trunk;
        Layout *layout;
        void *object;
        Button *button;
        Surface *picture;

        if (!DeckKeys_Pressed(KEY_RIGHT) && !DeckKeys_Pressed(KEY_DOWN)
                && !DeckKeys_Pressed(KEY_UP) && !DeckKeys_Pressed(KEY_LEFT) && !changed) return 0;
        trunk = TrunkPanel_Current;
        layout = &trunk->buttons[7].pictures;
        object = layout->list.ref.obj;
        VCALL(object, 0x00, &slot);
        VCALL(layout, 0x08, slot, 0xffffffffu);
        FIELD(uint32_t *, layout, 0x28)[slot] = 0;
        picture = ((OwnedPtr *)layout->list.images.first)[slot].ptr;
        VCALL(picture, SURFACE_GET_SIZE, &picture_width, &picture_height);
        button = &TrunkPanel_Current->buttons[7];
        VCALL(button, BUTTON_GET_POS, &button_x, &button_y);
        x = button_x + picture_width / 2;
        y = button_y + picture_height / 2;
        goto finish;
    }
    case 4: {
        int32_t slot = 0;
        int32_t button_index;
        TrunkPanel *trunk;
        Button *button;
        Layout *layout;
        void *object;
        Surface *picture;

        if (DeckKeys_Pressed(KEY_RIGHT) || DeckKeys_Pressed(KEY_DOWN)) {
            changed = 1;
            CURSOR_AT(self) = CURSOR_AT(self) + 1;
            CURSOR_AT(self) = CURSOR_AT(self) % 7;
        }
        if (DeckKeys_Pressed(KEY_UP) || DeckKeys_Pressed(KEY_LEFT)) {
            uint32_t previous = CURSOR_AT(self);

            CURSOR_AT(self) = previous - 1;
            if (previous == 0) CURSOR_AT(self) = 6;
        } else if (!changed) {
            return 0;
        }

        button_index = CURSOR_AT(self);
        trunk = TrunkPanel_Current;
        button = &trunk->buttons[button_index];
        layout = &button->pictures;
        object = layout->list.ref.obj;
        VCALL(object, 0x00, &slot);
        VCALL(layout, 0x08, slot, 0xffffffffu);
        FIELD(uint32_t *, layout, 0x28)[slot] = 0;
        picture = ((OwnedPtr *)layout->list.images.first)[slot].ptr;
        VCALL(picture, SURFACE_GET_SIZE, &picture_width, &picture_height);
        button = &TrunkPanel_Current->buttons[button_index];
        VCALL(button, BUTTON_GET_POS, &button_x, &button_y);
        x = button_x + picture_width / 2;
        y = button_y + picture_height / 2;
        goto finish;
    }
    default:
        return 0;
    }

finish:
    CALL(PointerGlide_Start, Pointer_Object, x, y);
    FIELD(int32_t, DeckEdit_Current, 0x61d0) = -6;
    return 0;
}
