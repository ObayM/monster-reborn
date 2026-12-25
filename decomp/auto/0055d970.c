#include "../types/game_file.h"

/* saves the buffer's vector into the file named by the string argument, then releases that string's text */
GAME_FN(0x55d970, THISCALL, uint32_t, ByteBuffer_SaveFile,
        (uint8_t *self, uint32_t path_alloc, uint32_t path_text, uint32_t path_length, uint32_t path_room))
{
    GameFile file;
    uint32_t result;
    uint32_t release_ptr;

    CALL(GameFile_Construct, (uint32_t)&file);

    result = CALL(GameFile_SaveVector, (uint32_t)&file,
                  (uint32_t)STACK_ARGS(uint32_t, 0),
                  self + 4);

    CALL(GameFile_Destruct, &file);

    /* the string argument goes out of scope here: its text is dropped unless someone else still uses it */
    release_ptr = ((volatile uint32_t *)STACK_ARGS(uint32_t, 0))[1];
    if (release_ptr != 0) {
        uint8_t refcount = *(volatile uint8_t *)(release_ptr - 1);

        if (refcount != 0 && refcount != 0xff) {
            *(volatile uint8_t *)(release_ptr - 1) = (uint8_t)(refcount - 1);
            return result;
        }
        CALL(Mem_Free, release_ptr - 1);
    }

    return result;
}
