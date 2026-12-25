#include "../types/deck_table.h"

/* the string destructor: drops one user of a text, freeing it when the last one leaves */
static void ReleaseRef32(uint32_t text) {
    if (text != 0) {
        uint8_t users = *(uint8_t *)(text - 1);
        if (users != 0 && users != 0xff) {
            *(uint8_t *)(text - 1) = (uint8_t)(users - 1);
        } else {
            CALL(Mem_Free, text - 1);
        }
    }
}

/* finds the first card in the row whose name starts with the text typed so far, wrapping back to the top once; -1 if none */
GAME_FN(0x4630b0, THISCALL, int32_t, TypeAhead_FindMatch,
        (TypeAhead *self, uint32_t str_alloc, uint32_t str_text, uint32_t str_length, uint32_t str_room,
         int32_t startIndex))
{
    String *argStr = STACK_ARGS(String, 0);   /* the text typed so far, passed by value, still on the stack */

    if (self->typed.length == 0) {
        CALL(String_AssignSub, &self->typed, argStr, 0, String_NoPosition);
    } else {
        uint32_t typed_end;
        uint32_t arg_end;
        uint8_t typed_last;
        uint8_t arg_last;

        CALL(String_Freeze, &self->typed);
        typed_end = (uint32_t)self->typed.text;
        if (typed_end != 0) {
            typed_end += self->typed.length;
        }

        CALL(String_Freeze, argStr);
        arg_end = (uint32_t)argStr->text;
        if (arg_end != 0) {
            arg_end += argStr->length;
        }

        typed_last = *(uint8_t *)(typed_end - 1);
        arg_last = *(uint8_t *)(arg_end - 1);

        if (typed_last == arg_last || (int32_t)self->unknown_00 >= 15) {
            CALL(String_AssignSub, &self->typed, argStr, 0, String_NoPosition);
        } else {
            CALL(String_AppendSub, &self->typed, argStr, 0, String_NoPosition);
        }
    }

    String name, scratch, match;
    int32_t count;
    int32_t index;
    uint32_t offset;

    name.alloc = (uint8_t)startIndex;
    self->unknown_00 = 0;
    CALL(String_Tidy, &name, 0);

    if (self->cards->first == 0) {
        count = 0;
    } else {
        count = (int32_t)(self->cards->last - self->cards->first) >> 4;
    }

restart:
    index = startIndex;
    if (index >= count) {
        goto not_found;
    }

    offset = (uint32_t)index << 4;
    for (;;) {
        uint32_t tile = *(uint32_t *)(self->cards->first + offset + 4);
        uint32_t card_id;
        if (self->unknown_14 != 0) {
            card_id = *(uint32_t *)tile;
        } else {
            card_id = *(uint32_t *)(tile + 0x50);
        }

        const uint8_t *card_name = (const uint8_t *)CALL(Card_Name, card_id);
        uint32_t name_length = 0;
        while (card_name[name_length] != 0) {
            name_length++;
        }
        CALL(String_AssignN, &name, card_name, name_length);

        CALL(String_StripAccents, &name);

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
        uint32_t match_text = (uint32_t)copy->text;
        if (match_text == 0) {
            match_text = ADDR(String_Empty);
        }

        uint32_t compare = CALL(String_CompareSub, &self->typed, 0, self->typed.length,
                                match_text, match_length);
        CALL(String_Tidy, &match, 1);

        if (compare == 0) {
            CALL(String_Tidy, &scratch, 1);
            CALL(String_Tidy, &name, 1);
            ReleaseRef32((uint32_t)argStr->text);
            return index;
        }
        CALL(String_Tidy, &scratch, 1);

        {
            int32_t next = (int32_t)((uint32_t)index + 1);
            uint32_t next_offset = offset + 0x10;
            int more = (next < count);
            index = next;
            offset = next_offset;
            if (!more) {
                break;
            }
        }
    }

not_found:
    {
        int32_t start = startIndex;
        if (start != 0) {
            int32_t rest = (int32_t)((uint32_t)start - 1);
            startIndex = 0;
            count = rest;
            goto restart;
        }
    }

    ReleaseRef32((uint32_t)name.text);
    name.text = NULL;
    name.length = 0;
    name.room = 0;
    ReleaseRef32((uint32_t)argStr->text);
    return -1;
}
