#include "../types/std.h"

/* Deletes the file named by the object's normalized path; returns 1 on deletion failure, 0 on success, or -1 if no path. */
GAME_FN(0x540f90, STDCALL, uint32_t, GameFile_DeleteOnDisk, (String *path)) {
    uint8_t *frame;
    uint32_t text;
    uint32_t name;
    uint32_t deleted;
    uint8_t ref;

    if (path->length == 0) {
        return 0xffffffff;
    }

    frame = (uint8_t *)guest_frame();
    CALL(Path_Normalize, frame, path);

    text = *(uint32_t *)(frame + 4);
    name = text;
    if (name == 0) {
        name = ADDR(String_Empty);
    }

    deleted = WIN32(DeleteFileA, name);

    text = *(uint32_t *)(frame + 4);
    if (text != 0) {
        ref = *(uint8_t *)(text - 1);
        if (ref != 0 && ref != 0xff) {
            *(uint8_t *)(text - 1) = (uint8_t)(ref - 1);
            return (deleted == 0) ? 1 : 0;
        }
        CALL(Mem_Free, text - 1);
    }

    return (deleted == 0) ? 1 : 0;
}
