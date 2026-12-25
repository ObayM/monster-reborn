#include "../types/deck_store.h"

/* Builds "<source>/trunk.ydt" into a local path string, opens it, and on failure stores the source into self->name. */
GAME_FN(0x44ac10, THISCALL, int32_t, DeckStore_OpenTrunk, (DeckStore *self, String *source)) {
    String path;
    const char *suffix = (const char *)STR(0x5ebb3c, "/trunk.ydt"); /* "/trunk.ydt" */

    path.alloc = source->alloc;
    String_Reset(&path);

    CALL(String_AssignSub, &path, source, 0, String_NoPosition);

    uint32_t suffix_len = 0;
    while (suffix[suffix_len] != '\0') suffix_len++;

    if (String_NoPosition - path.length <= suffix_len)
        CALL(String_ThrowLengthError);

    if (suffix_len != 0) {
        uint32_t new_length = path.length + suffix_len;
        if ((uint8_t)CALL(String_Reserve, &path, new_length, 0) != 0) {
            char *dst = path.text + path.length;
            for (uint32_t i = 0; i < suffix_len; i++)
                dst[i] = suffix[i];
            CALL(String_SetLength, &path, new_length);
        }
    }

    int32_t handle = (int32_t)CALL(SaveFile_LoadFrom, SaveFile_Instance, &path);
    if (handle == 0) {
        CALL(String_AssignSub, &self->name, source, 0, String_NoPosition);
        CALL_FAST(AT_DeckStore_LoadTrunkDeck, DeckStore_Instance, 0, &path);
    }

    if (path.text != NULL) {
        uint8_t *users = (uint8_t *)path.text - 1;
        uint8_t uses = *users;
        if (uses == 0 || uses == 0xff) {
            CALL(Mem_Free, users);
        } else {
            *users = (uint8_t)(uses - 1);
        }
    }

    return handle;
}
