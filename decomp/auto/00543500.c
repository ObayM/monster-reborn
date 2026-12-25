#include "../types/std.h"

/* lets go of the shared text that Path_Normalize left behind */
static void ReleaseText(char *text) {
    if (text != 0) {
        uint8_t *users = (uint8_t *)text - 1;
        uint8_t ref = *users;
        if (ref == 0 || ref == 0xff) {
            CALL(Mem_Free, users);
        } else {
            *users = (uint8_t)(ref - 1);
        }
    }
}

/* resolves path, opens the file for writing (truncate an existing one, otherwise create it), writes size bytes of data, closes it */
GAME_FN(0x543500, STDCALL, uint32_t, GameFile_SaveData, (String *path, void *data, uint32_t size)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    String *normalized = (String *)(frame + 0xc);
    String *result;
    char *text;
    uint32_t file;

    result = (String *)CALL(Path_Normalize, normalized, path);
    text = result->text;
    if (text == 0) text = (char *)ADDR(String_Empty);
    file = WIN32(CreateFileA, text, 0x40000000, 0, 0, 5, 0x80, 0);
    ReleaseText(normalized->text);

    if (file == 0xffffffff) {
        result = (String *)CALL(Path_Normalize, normalized, path);
        text = result->text;
        if (text == 0) text = (char *)ADDR(String_Empty);
        file = WIN32(CreateFileA, text, 0x40000000, 0, 0, 1, 0x80, 0);
        ReleaseText(normalized->text);
        if (file == 0xffffffff)
            return 1;
    }

    uint32_t *written = (uint32_t *)(frame + 0x20);
    *written = 0;
    if (WIN32(WriteFile, file, data, size, written, 0) == 0) {
        WIN32(CloseHandle, file);
        return 2;
    }
    return (WIN32(CloseHandle, file) != 0) ? 0 : 3;
}
