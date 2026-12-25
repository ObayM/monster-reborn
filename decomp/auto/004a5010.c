#include "../types/file_finder.h"

/* constructor: initialises a path/filter object whose embedded string (at +4) is set to "*.*" */
GAME_FN(0x4a5010, THISCALL, uint32_t, FileFinder_Construct, (FileFinder *self)) {
    String *pattern = &self->pattern;
    const char *src = (const char *)ADDR(FileFinder_AllFilesPattern);
    uint32_t len, i;

    pattern->alloc = 0;
    pattern->text = NULL;
    pattern->length = 0;
    pattern->room = 0;
    self->folder.alloc = 0;
    self->folder.text = NULL;
    self->folder.length = 0;
    self->folder.room = 0;
    self->archive_path.text = NULL;
    self->archive_path.alloc = 0;
    self->archive_path.length = 0;
    self->archive_path.room = 0;
    self->vtbl = ADDR(FileFinder_Vtable);
    self->find = 0xffffffff;
    self->archive = 0xffffffff;
    self->child = NULL;

    len = 0;
    while (src[len] != 0) len++;

    if (CALL_THIS(AT_String_MaxSize, pattern) < len) {
        CALL(String_ThrowLengthError);
    }

    /* std::string::assign: let go of the old text, grow the buffer if needed, then copy */
    {
        uint8_t *text = (uint8_t *)pattern->text;
        int copy = 1;
        int grow = 0;
        if (text == NULL || text[-1] == 0 || text[-1] == 0xff) {
            if (len == 0) {
                CALL(String_Tidy, pattern, 1);
                copy = 0;
            } else {
                uint32_t room = pattern->room;
                if (room > 0x1f || room < len) {
                    CALL(String_Tidy, pattern, 1);
                    grow = 1;
                }
            }
        } else {
            uint8_t users = text[-1];
            if (len == 0) {
                text[-1] = users - 1;
                CALL(String_Tidy, pattern, 0);
                copy = 0;
            } else {
                grow = 1;
            }
        }
        if (copy) {
            uint8_t *dst;
            if (grow) {
                CALL(String_Grow, pattern, len);
            }
            dst = (uint8_t *)pattern->text;
            for (i = 0; i < len; i++) {
                dst[i] = (uint8_t)src[i];
            }
            CALL(String_SetLength, pattern, len);
        }
    }

    self->recurse = 1;
    self->unknown_29 = 1;
    self->unknown_30 = 0;
    return (uint32_t)self;
}
