#include "../types/game_file.h"

/* copies the file's path into dest, capped at String_NoPosition characters, sharing the text buffer when the whole path fits */
GAME_FN(0x543630, THISCALL, String *, GameFile_GetPath, (GameFile *self, String *dest)) {
    String *source = &self->path;

    dest->alloc = source->alloc;
    dest->text = NULL;
    dest->length = 0;
    dest->room = 0;

    uint32_t length = source->length;
    uint32_t limit = String_NoPosition;
    uint32_t count = limit < length ? limit : length;

    if (dest == source) {
        if (count != 0)
            CALL(String_ThrowOutOfRange);

        CALL(Str_Unshare, dest);

        uint32_t rest = dest->length - count;
        uint32_t keep = rest < limit ? rest : limit;

        if (keep != 0) {
            char *text = dest->text;
            CALL(Mem_MoveBytes, text + count, text + count + keep, rest - keep);

            uint32_t size = dest->length - keep;
            if ((uint8_t)CALL(String_Reserve, dest, size, 0))
                CALL(String_SetLength, dest, size);
        }

        CALL(Str_Unshare, dest);
        return dest;
    }

    if (count != 0 && count == length) {
        char *text = (char *)String_Text(source);
        if (*(uint8_t *)(text - 1) < 0xfe) {
            CALL(String_Tidy, dest, 1);

            text = (char *)String_Text(source);
            dest->text = text;
            dest->length = source->length;
            dest->room = source->room;
            ++*(uint8_t *)(text - 1);
            return dest;
        }
    }

    if ((uint8_t)CALL(String_Reserve, dest, count, 1)) {
        const char *text = String_Text(source);
        uint8_t *out = dest->text;
        for (uint32_t i = 0; i < count; i++)
            out[i] = text[i];

        dest->length = count;
        dest->text[count] = 0;
    }

    return dest;
}
