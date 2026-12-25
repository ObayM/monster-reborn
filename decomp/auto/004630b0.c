#include "../types/card_tile.h"
#include "../types/deck_table.h"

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
