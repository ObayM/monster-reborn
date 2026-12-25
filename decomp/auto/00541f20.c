#include "../types/game_file.h"

/* decrement a shared string header's user count, freeing it when the count is 0 or 0xff */
static void ReleaseStringHeader(uint32_t text) {
    uint8_t count = FIELD(uint8_t, text - 1, 0);
    if (count == 0 || count == 0xff) {
        CALL(Mem_Free, text - 1);
    } else {
        FIELD(uint8_t, text - 1, 0) = (uint8_t)(count - 1);
    }
}

/* opens the path as given, then the path inside each search directory, reporting the last attempt */
GAME_FN(0x541f20, THISCALL, uint32_t, GameFile_OpenInSearchPaths, (GameFile *self, String *path, uint32_t mode)) {
    volatile uint32_t ref[4];   /* the normalized path first, then the shared search-path reference, reread after every call */
    uint32_t dirText[4];        /* "directory/" as a scratch String */
    uint32_t fullPath[4];       /* "directory/path" as a scratch String */
    uint32_t text, opened, node, list, entry, end, next;
    int more;

    text = CALL(Path_Normalize, (uint32_t)ref, path);
    opened = CALL(GameFile_Open, self, text, mode);
    CALL(String_Tidy, (uint32_t)ref, 1);
    if (opened == 0) return 0;

    node = CALL(GameFile_GetSearchPaths, (uint32_t)ref);
    list = FIELD(uint32_t, node, 4);
    ref[0] = ADDR(StringListRef_Vtable);
    CALL(SharedRef_ReleaseStringList, (uint32_t)ref);
    if (list == 0) return opened;

    node = CALL(GameFile_GetSearchPaths, (uint32_t)ref);
    node = FIELD(uint32_t, node, 4);
    entry = FIELD(uint32_t, node, 4);
    ref[0] = ADDR(StringListRef_Vtable);
    CALL(SharedRef_ReleaseStringList, (uint32_t)ref);

    for (;;) {
        node = CALL(GameFile_GetSearchPaths, (uint32_t)ref);
        node = FIELD(uint32_t, node, 4);
        end = FIELD(uint32_t, node, 8);
        ref[0] = ADDR(StringListRef_Vtable);
        more = (entry != end);
        next = ref[2];

        /* let go of the borrowed reference, the way its destructor does */
        if (next != 0) {
            if (next == (uint32_t)ref) {
                if (ref[1] != 0) {
                    CALL(StringList_Delete, ref[1], 1);
                }
            } else {
                FIELD(uint32_t, next, 0xc) = ref[3];
                FIELD(uint32_t, ref[3], 8) = ref[2];
            }
            ref[3] = 0;
            ref[2] = 0;
        }
        ref[1] = 0;
        ref[0] = ADDR(BaseRef_Vtable);
        if (!more) return opened;

        text = CALL(String_CopyAppendChar, (uint32_t)dirText, entry, 0x2f);
        text = CALL(String_Concat, (uint32_t)fullPath, text, path);
        opened = CALL(GameFile_Open, self, text, mode);

        if (fullPath[1] != 0) ReleaseStringHeader(fullPath[1]);
        fullPath[1] = 0;
        fullPath[2] = 0;
        fullPath[3] = 0;

        if (dirText[1] != 0) ReleaseStringHeader(dirText[1]);
        dirText[1] = 0;
        dirText[2] = 0;
        dirText[3] = 0;

        if (opened == 0) return 0;
        entry += 0x10;
    }
}
