#include "../types/std.h"

/* formats the text of the coming dialog and takes it over into the dialog's own string */
GAME_FN(0x5bf800, CDECLCALL, void, Dialog_SetText, (uint32_t message)) {
    String formatted;
    Dialog_Answer = 0;
    Dialog_Kind = 0;
    String *source = (String *)CALL(Dialog_FormatText, (uint32_t)&formatted, message);
    String *dialog = (String *)ADDR(Dialog_NextText);
    uint32_t npos = String_NoPosition;
    uint32_t count = source->length;
    if (npos < count)
        count = npos;

    if (source == dialog) {
        /* assigned to itself: cut off what follows the first count characters */
        if (Dialog_NextTextLength < count)
            CALL(String_ThrowOutOfRange);
        CALL(Str_Unshare, dialog);
        uint32_t length = Dialog_NextTextLength;
        uint32_t tail = npos;
        if (length - count < tail)
            tail = length - count;
        if (tail != 0) {
            uint32_t end = Dialog_NextTextStart + count;
            CALL(Mem_MoveBytes, end, end + tail, length - tail - count);
            uint32_t new_length = Dialog_NextTextLength - tail;
            if (CALL(String_Reserve, dialog, new_length, 0) & 0xff)
                CALL(String_SetLength, dialog, new_length);
        }
        CALL(String_Erase, dialog, 0, 0);
    } else {
        int shared = 0;
        if (count != 0 && count == source->length) {
            uint32_t text = FIELD(uint32_t, source, 4);
            if (text == 0)
                text = ADDR(String_Empty);
            if (*(uint8_t *)(text - 1) < 0xfe) {
                /* share the source's text and count one more user */
                CALL(String_Tidy, dialog, 1);
                uint32_t taken = FIELD(uint32_t, source, 4);
                if (taken == 0)
                    taken = ADDR(String_Empty);
                Dialog_NextTextStart = taken;
                Dialog_NextTextLength = source->length;
                Dialog_NextTextRoom = source->room;
                *(uint8_t *)(taken - 1) += 1;
                shared = 1;
            }
        }
        if (!shared && (CALL(String_Reserve, dialog, count, 1) & 0xff)) {
            uint8_t *from = (uint8_t *)source->text;
            if (from == NULL)
                from = (uint8_t *)ADDR(String_Empty);
            uint8_t *to = (uint8_t *)Dialog_NextTextStart;
            for (uint32_t i = 0; i < count; i++)
                to[i] = from[i];
            CALL(String_SetLength, dialog, count);
        }
    }

    if (formatted.text != NULL) {
        uint8_t *users = (uint8_t *)formatted.text - 1;
        uint8_t left = *users;
        if (left != 0 && left != 0xff) {
            *users = (uint8_t)(left - 1);
            Dialog_IsWaiting = 1;
            return;
        }
        CALL(Mem_Free, users);
    }
    Dialog_IsWaiting = 1;
}
