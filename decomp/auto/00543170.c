#include "../types/game_file.h"

/* tries the name as is, then again with each search path of GameFile_SearchPathList prefixed; 0 as soon as one load fails */
GAME_FN(0x543170, THISCALL, uint32_t, GameFile_LoadInSearchPaths, (GameFile *self, uint32_t name)) {
    String fullPath;
    String dirPath;
    String *searchPath;
    uint32_t res;
    uint32_t withSlash;
    uint32_t full;
    uint8_t *text;
    uint8_t users;

    res = CALL(GameFile_Load, self, name);
    if (res == 0) return 0;
    if (GameFile_SearchPathList == 0) return res;
    searchPath = (String *)FIELD(uint32_t, GameFile_SearchPathList, 4);
    if (searchPath == (String *)FIELD(uint32_t, GameFile_SearchPathList, 8)) return res;
    do {
        withSlash = CALL(String_CopyAppendChar, &dirPath, searchPath, '/');
        full = CALL(String_Concat, &fullPath, withSlash, name);
        res = CALL(GameFile_Load, self, full);

        text = fullPath.text;
        if (text != 0) {
            users = text[-1];
            if (users == 0 || users == 0xff) {
                CALL(Mem_Free, text - 1);
            } else {
                text[-1] = (uint8_t)(users - 1);
            }
        }
        fullPath.text = 0;
        fullPath.length = 0;
        fullPath.room = 0;

        text = dirPath.text;
        if (text != 0) {
            users = text[-1];
            if (users == 0 || users == 0xff) {
                CALL(Mem_Free, text - 1);
            } else {
                text[-1] = (uint8_t)(users - 1);
            }
        }
        dirPath.text = 0;
        dirPath.length = 0;
        dirPath.room = 0;

        if (res == 0) return 0;
        searchPath++;
    } while (searchPath != (String *)FIELD(uint32_t, GameFile_SearchPathList, 8));
    return res;
}
