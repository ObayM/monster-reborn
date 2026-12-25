#include "../types/surface.h"

/* Loads a picture and keeps its file name for restoring. */
GAME_FN(0x4aa4b0, THISCALL, uint32_t, Surface_LoadAndRemember,
        (Surface *self, uint32_t name_alloc, uint32_t name_text, uint32_t name_length, uint32_t name_room,
         uint32_t load_option)) {
    String copy;
    String *kept = &self->file_name;

    VCALL(self, SURFACE_RESET_KEY_COLOR);
    CALL(String_CopyConstruct, &copy, STACK_ARGS(uint32_t, 0));
    uint32_t *words = (uint32_t *)&copy;
    uint32_t result = VCALL(self, SURFACE_LOAD, words[0], words[1], words[2], words[3], load_option);

    if (result == 0) {
        uint32_t npos = String_NoPosition;
        uint32_t count = name_length;
        if (npos < count)
            count = npos;

        if ((uint32_t)kept == (uint32_t)STACK_ARGS(uint32_t, 0)) {
            /* the caller passed our own file name: remove its first count bytes in place */
            if (kept->length < count)
                CALL(String_ThrowOutOfRange);
            CALL(Str_Unshare, kept);
            uint32_t rest = kept->length - count;
            if (rest < npos)
                npos = rest;
            if (npos != 0) {
                uint32_t base = count + (uint32_t)kept->text;
                CALL(Mem_MoveBytes, base, base + npos, rest - npos);
                uint32_t new_length = kept->length - npos;
                if ((uint8_t)CALL(String_Reserve, kept, new_length, 0))
                    CALL(String_SetLength, kept, new_length);
            }
            CALL(String_Erase, kept, 0, 0);
        } else {
            if (count != 0 && count == name_length) {
                uint8_t *text = (uint8_t *)name_text;
                if (text == 0)
                    text = (uint8_t *)ADDR(String_Empty);
                if (text[-1] < 0xfe) {
                    /* the text can be shared, so just point the file name at it */
                    CALL(String_Tidy, kept, 1);
                    text = (uint8_t *)name_text;
                    if (text == 0)
                        text = (uint8_t *)ADDR(String_Empty);
                    kept->text = (char *)text;
                    kept->length = name_length;
                    kept->room = name_room;
                    text[-1]++;
                    goto done;
                }
            }
            if ((uint8_t)CALL(String_Reserve, kept, count, 1)) {
                uint8_t *from = (uint8_t *)name_text;
                if (from == 0)
                    from = (uint8_t *)ADDR(String_Empty);
                uint8_t *to = (uint8_t *)kept->text;
                for (uint32_t i = 0; i < count; i++)
                    to[i] = from[i];
                CALL(String_SetLength, kept, count);
            }
        }
done:
        self->load_option = (uint8_t)load_option;
    }

    uint8_t *text = (uint8_t *)name_text;
    if (text != 0) {
        uint8_t users = text[-1];
        if (users == 0 || users == 0xff)
            CALL(Mem_Free, text - 1);
        else
            text[-1] = users - 1;
    }
    return result;
}
