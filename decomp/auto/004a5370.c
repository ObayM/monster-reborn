#include "../types/file_finder.h"

/* Assigns the folder from the argument, then strips a trailing '/' or '\\' from it */
GAME_FN(0x4a5370, THISCALL, void, FileFinder_SetFolder, (FileFinder *self, String *path)) {
    String *folder = &self->folder;
    uint8_t c;

    CALL(String_AssignSub, folder, path, 0, String_NoPosition);
    if (folder->length == 0) return;

    /* make the buffer unshared and frozen, so the raw pointer to the text stays valid */
    uint8_t *text = (uint8_t *)folder->text;
    if (text != 0) {
        c = text[-1];
        if (c != 0 && c != 0xff) {
            CALL(String_Reserve, folder, folder->length, 0);
        }
    }
    text = (uint8_t *)folder->text;
    if (text != 0) text[-1] = 0xff;

    text = (uint8_t *)folder->text;
    uint8_t *last = (text != 0 ? text + folder->length : 0) - 1;
    c = *last;
    if (c != '/' && c != '\\') return;

    /* freeze again: the buffer may have moved, so turn the pointer into an offset afterwards */
    text = (uint8_t *)folder->text;
    if (text != 0) {
        c = text[-1];
        if (c != 0 && c != 0xff) {
            CALL(String_Reserve, folder, folder->length, 0);
        }
    }
    text = (uint8_t *)folder->text;
    if (text != 0) text[-1] = 0xff;

    uintptr_t pos = (uintptr_t)last;
    if (pos != 0) pos -= (uintptr_t)folder->text;
    if (folder->length < pos) CALL(String_ThrowOutOfRange);

    /* if the buffer is still shared, rebuild the string in its own buffer before cutting */
    uint8_t *old_text = (uint8_t *)folder->text;
    if (old_text != 0) {
        c = old_text[-1];
        if (c != 0 && c != 0xff) {
            uint32_t count = 0;
            CALL(String_Tidy, folder, 1);
            while (old_text[count] != 0) count++;
            CALL(String_AssignN, folder, old_text, count);
        }
    }

    if (folder->length == pos) return;

    text = (uint8_t *)folder->text;
    CALL(Mem_MoveBytes, text + pos, text + pos + 1, folder->length - 1 - pos);

    uint32_t new_length = folder->length - 1;
    if ((CALL(String_Reserve, folder, new_length, 0) & 0xff) == 0) return;
    folder->length = new_length;
    folder->text[new_length] = 0;
}
