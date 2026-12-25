#include "../types/card_tile.h"
#include "../types/deck_table.h"
#include "../pictures.h"
#include "../types/trunk_panel.h"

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
