#include "../types/game_file.h"

/* String_Free, keeping the user count in a local the way this function does */
static void release(String *s)
{
    if (s->text != NULL) {
        uint8_t *users = (uint8_t *)s->text - 1;
        uint8_t count = *users;
        if (count == 0 || count == 0xff) CALL(Mem_Free, users);
        else *users = count - 1;
    }
    String_Reset(s);
}

/* Looks for dummy.txt under up to 6 audio folders, starting with the language's, and starts the sound there. */
GAME_FN(0x4109b0, CDECLCALL, uint32_t, Audio_InitFiles, (void)) {
    struct {
        String path;
        String built;
        String full;
        GameFile file;
    } frame;

    String *path = &frame.path;
    String *built = &frame.built;
    String *full = &frame.full;
    GameFile *file = &frame.file;

    CALL(GameFile_Construct, file);
    path->alloc = 0;
    CALL(String_Tidy, path, 0);

    int32_t attempt = 0;
    for (;;) {
        int32_t pick = (int32_t)(((uint32_t)CALL(Language_Get) & 0xffff) + (uint32_t)attempt);
        uint32_t folder = CALL(Audio_BuildPath, built, pick % 6);
        CALL(String_AssignSub, path, folder, 0, String_NoPosition);
        release(built);

        uint32_t dummy = CALL(String_ConcatCStr, full, path, STR(0x5eb678, "/dummy.txt"));
        uint8_t found = CALL(GameFile_LoadInSearchPaths, file, dummy) == 0;
        release(full);
        if (found) break;
        if (++attempt >= 6) break;
    }

    uint32_t result = CALL(Audio_Init, String_Text(path)) & 0xff;
    release(path);
    CALL(GameFile_Destruct, file);
    return result;
}
