/* Typing a card name to jump to it */
#include "../types/card_tile.h"
#include "../types/deck_table.h"
#include "../pictures.h"
#include "../types/trunk_panel.h"

static void Release_Text(char *text) {
    if (text) {
        uint8_t *users = (uint8_t *)text - 1;
        uint8_t count = *users;
        if (count != 0 && count != 0xff)
            *users = count - 1;
        else
            CALL(Mem_Free, users);
    }
}

/* finds the first card from start whose name begins with what has been typed, wrapping to the top once, -1 if none */
GAME_FN(0x4630b0, THISCALL, int32_t, TypeAhead_FindMatch,
        (TypeAhead *self, uint32_t str_alloc, uint32_t str_text, uint32_t str_length, uint32_t str_room,
         int32_t startIndex)) {
    String *key = STACK_ARGS(String, 0);    /* the text typed just now, a String passed by value */

    if (self->typed.length == 0) {
        CALL(String_AssignSub, &self->typed, key, 0, String_NoPosition);
    } else {
        CALL(String_Freeze, &self->typed);
        uint32_t typed_end = (uint32_t)self->typed.text;
        if (typed_end)
            typed_end += self->typed.length;
        CALL(String_Freeze, key);
        uint32_t key_end = (uint32_t)key->text;
        if (key_end)
            key_end += key->length;
        uint8_t typed_last = *(uint8_t *)(typed_end - 1);
        uint8_t key_last = *(uint8_t *)(key_end - 1);
        /* a new letter is added, the same one again or one after a pause starts over */
        if (typed_last == key_last || (int32_t)self->unknown_00 >= 15)
            CALL(String_AssignSub, &self->typed, key, 0, String_NoPosition);
        else
            CALL(String_AppendSub, &self->typed, key, 0, String_NoPosition);
    }

    String name, scratch, match;
    int32_t count;
    int32_t index;
    uint32_t offset;

    name.alloc = (uint8_t)startIndex;
    self->unknown_00 = 0;
    CALL(String_Tidy, &name, 0);

    if (self->cards->first == 0)
        count = 0;
    else
        count = (int32_t)(self->cards->last - self->cards->first) >> 4;

    for (;;) {
        for (index = startIndex, offset = (uint32_t)index << 4; index < count; index++, offset += 0x10) {
            void *found = (void *)*(uint32_t *)(self->cards->first + offset + 4);
            uint32_t card_id = self->unknown_14 != 0 ? ((CardEntry *)found)->card : ((CardTile *)found)->card;

            const uint8_t *card_name = (const uint8_t *)CALL(Card_Name, card_id);
            uint32_t name_length = 0;
            while (card_name[name_length] != 0)
                name_length++;
            CALL(String_AssignN, &name, card_name, name_length);

            CALL(String_StripAccents, &name);

            /* lower case, through std::string's operator[] */
            uint32_t length = name.length;
            if ((int32_t)length > 0) {
                uint32_t i = 0;
                do {
                    char *text = name.text;
                    uint8_t *from;
                    uint8_t *to;

                    if (length < i || text == 0) {
                        from = (uint8_t *)ADDR(String_Empty);
                    } else {
                        CALL(String_Freeze, &name);
                        text = name.text;
                        length = name.length;
                        from = (uint8_t *)(text + i);
                    }

                    if (length < i || text == 0) {
                        to = (uint8_t *)ADDR(String_Empty);
                    } else {
                        CALL(String_Freeze, &name);
                        to = (uint8_t *)(name.text + i);
                    }

                    *to = (uint8_t)CALL(Crt_ToLower, (int32_t)(int8_t)*from);

                    length = name.length;
                    i++;
                } while ((int32_t)length > (int32_t)i);
            }

            CALL(String_Substr, &name, &scratch, 0, self->typed.length);
            String *copy = (String *)CALL(String_Substr, &name, &match, 0, self->typed.length);
            uint32_t match_length = copy->length;
            const char *match_text = String_Text(copy);

            uint32_t compare = CALL(String_CompareSub, &self->typed, 0, self->typed.length,
                                    match_text, match_length);
            CALL(String_Tidy, &match, 1);

            if (compare == 0) {
                CALL(String_Tidy, &scratch, 1);
                CALL(String_Tidy, &name, 1);
                Release_Text(key->text);
                return index;
            }
            CALL(String_Tidy, &scratch, 1);
        }
        if (startIndex == 0)
            break;
        count = startIndex - 1;
        startIndex = 0;
    }

    Release_Text(name.text);
    String_Reset(&name);
    Release_Text(key->text);
    return -1;
}

/* starts an empty search string; the allocator byte is the empty allocator's leftover, here the high byte of self */
GAME_FN(0x463d30, THISCALL, TypeAhead *, TypeAhead_Construct, (TypeAhead *self))
{
    self->typed.alloc = (uint8_t)((uint32_t)self >> 24);
    self->typed.text = NULL;
    self->typed.length = 0;
    self->typed.room = 0;
    return self;
}

static int Text_Length(const char *s) {
    int n = 0;
    while (s[n]) n++;
    return n;
}

static int FindMatch(DeckTable *self, int row, String *typed, int from) {
    uint32_t *copy = (uint32_t *)(guest_frame() - 20);   /* a string passed by value */
    guest_shift(-20);
    CALL(String_CopyConstruct, copy, typed);
    guest_shift(20);
    return CALL(TypeAhead_FindMatch, &self->type_ahead[row], copy[0], copy[1], copy[2], copy[3], from);
}

/* a letter was typed in the deck editor: goes to the next card whose name starts with what's been typed,
 * and puts the pointer there */
GAME_FN(0x468c30, THISCALL, void, DeckTable_TypeToFind, (DeckTable *self)) {
    String typed;
    int row, index, width, height, slot;

    typed.alloc = ORIG_STACK(uint8_t, 0x13);
    CALL(String_Tidy, &typed, 0);
    uint8_t *keyboard = (uint8_t *)Keyboard_Object;
    if (FIELD(int, keyboard, 0x11c) == 2) {
        CALL(String_AssignN, &typed, keyboard + 0x114, Text_Length((char *)keyboard + 0x114));
        CALL(String_AppendN, &typed, DeckTable_SearchText, Text_Length(DeckTable_SearchText));
    } else {
        CALL(String_AssignN, &typed, DeckTable_SearchText, Text_Length(DeckTable_SearchText));
    }
    if (typed.text) CALL(String_Freeze, &typed);

    CardTile *card;
    if (CALL(Ctype_IsControl, typed.text ? *typed.text : String_Empty)
            || !(card = (CardTile *)CALL(DeckTable_GetCursorCard, self, &row, &index))) {
        CALL(String_Tidy, &typed, 1);
        return;
    }

    Vector *cards = &self->rows[row];
    Vector *shown = row == DECK_ROW_TRUNK ? &self->shown[DECK_ROW_TRUNK] : cards;   /* the trunk shows a sorted list */
    int top = row == DECK_ROW_TRUNK ? TrunkPanel_ScrollTop : 0;
    int count = shown->first ? (shown->last - shown->first) >> 4 : 0;
    index += top;
    index = FindMatch(self, row, &typed, index + 1 >= count ? 0 : index + 1);
    if (index == -1) goto done;

    if (row != DECK_ROW_TRUNK) {
        card = (CardTile *)((SharedRef *)cards->first)[index].obj;
        if (!card) goto done;
        int x = card->x;
        int y = card->y;
        uint32_t picture_of_card;
        if (card->turn > 0x7f) {
            picture_of_card = CALL(ImageList_Get, PICTURES, card->sprite.card);
        } else {
            slot = 0;
            picture_of_card = picture((void *)PICTURES, &slot);
        }
        PICTURE_SIZE(picture_of_card, &width, &height);
        CALL(PointerGlide_Start, Pointer_Object, x - width / 2 + 2, height / 2 + y - 2);
    } else {
        int scroll = -1;
        if (index > top + 9) {
            scroll = index - 9;
            card = (CardTile *)((SharedRef *)cards->first)[9].obj;
            index = 9;
        } else if (index < top) {
            scroll = index;
            card = (CardTile *)((SharedRef *)cards->first)[0].obj;
            index = 0;
        } else {
            index -= top;
        }
        if (scroll != -1) ((TrunkPanel *)TrunkPanel_Current)->scroll.value = scroll;
        PICTURE_SIZE(CALL(ImageList_Get, PICTURES, card->turn > 0x7f ? card->sprite.card : 0), &width, &height);
        CALL(PointerGlide_Start, Pointer_Object, TrunkPanel_SlideX + DeckTable_ListOriginX + 20,
             DeckTable_OriginY + index * 55 + 28);
    }

    if (row == DECK_ROW_TRUNK) {
        self->cursor_area = 2;
        self->cursor[2] = index;
    } else {
        self->cursor_area = 1;
        self->cursor[1] = index;
        self->cursor_row = row;
    }

done:
    if (typed.text) {
        uint8_t *users = (uint8_t *)typed.text - 1;
        if (*users && *users != 0xff) --*users;
        else CALL(Mem_Free, users);
    }
}

/* one entry of a row table: the card number sits at +4 */
typedef struct CursorRowEntry {
    uint8_t  pad00[4];
    uint32_t card;         /* 0x04 */
    uint8_t  pad08[8];
} CursorRowEntry;
_Static_assert(sizeof(CursorRowEntry) == 0x10, "CursorRowEntry");

/* one 0x10-stride slot per deck row, pointing at that row's entry table */
typedef struct CursorRowSlot {
    CursorRowEntry *entries; /* 0x00 */
    uint8_t  pad04[0x0c];
} CursorRowSlot;
_Static_assert(sizeof(CursorRowSlot) == 0x10, "CursorRowSlot");

typedef struct TypeAheadRows {
    uint8_t  pad00[4];
    uint32_t mode;         /* 0x04  1: take the row the cursor is on, 2: always the trunk */
    uint8_t  pad08[4];
    uint32_t index;        /* 0x0c  entry in the row's table */
    uint32_t trunk_index;  /* 0x10  entry in the trunk's table */
    uint8_t  pad14[8];
    int32_t  row;          /* 0x1c  the row the cursor is on */
    uint8_t  pad20[4];
    CursorRowSlot rows[4]; /* 0x24  main, side, fusion and trunk */
} TypeAheadRows;
_Static_assert(offsetof(TypeAheadRows, mode) == 0x04 && offsetof(TypeAheadRows, index) == 0x0c &&
               offsetof(TypeAheadRows, trunk_index) == 0x10 && offsetof(TypeAheadRows, row) == 0x1c &&
               offsetof(TypeAheadRows, rows) == 0x24, "TypeAheadRows");

/* the card number under the cursor, reporting the row and the entry in it */
GAME_FN(0x469080, THISCALL, uint32_t, DeckTable_GetCursorCard,
        (TypeAheadRows *self, uint32_t *out_row, uint32_t *out_index)) {
    int32_t row = self->row;
    if (row < 0)
        return 0;
    uint32_t mode = self->mode;
    if (mode == 1) {
        *out_row = (uint32_t)row;
        uint32_t index = self->index;
        *out_index = index;
        return self->rows[row].entries[index].card;
    }
    if (mode == 2) {
        *out_row = DECK_ROW_TRUNK;
        uint32_t index = self->trunk_index;
        *out_index = index;
        return self->rows[DECK_ROW_TRUNK].entries[index].card;
    }
    return 0;
}
