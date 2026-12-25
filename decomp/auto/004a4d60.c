#include "../types/dib.h"
#include "../types/game_file.h"

/* Text_Release, as a function of its own */
static void release_text(uint8_t *text) {
    if (text != 0) {
        uint8_t users = text[-1];
        if (users == 0 || users == 0xff)
            CALL(Mem_Free, text - 1);
        else
            text[-1] = users - 1;
    }
}

/* Loads a picture into the Dib through the decoder factory. 0 when that worked, else 1 to 4 for the step that
 * failed (0 also when the fourth method of the decoder returns 0 for a 32 bit picture).
 * The four words after self are a String passed by value. */
GAME_FN(0x4a4d60, THISCALL, uint32_t, Dib_Load,
        (Dib *self, uint32_t name_alloc, uint8_t *name_text, uint32_t name_length, uint32_t name_room,
         uint32_t bit_count)) {
    GameFile file;
    uint32_t width, height;

    CALL(GameFile_Construct, &file);
    CALL(GameFile_LoadInSearchPaths, &file, STACK_ARGS(String, 0));

    uint32_t factory = Surface_DecoderFactory;
    uint32_t decoder = VCALL(factory, 0);
    int owned = decoder != 0;
    uint32_t code = 0;

    if (VCALL(decoder, 0, &file) != 0)
        code = 1;
    else if (VCALL(decoder, 4, &width, &height) != 0)
        code = 2;
    else if (CALL(Dib_Create, self, width, height, bit_count) != 0)
        code = 3;

    if (code == 0 && !(bit_count == 32 && VCALL(decoder, 0xc, self->bits, self->width << 2) == 0)) {
        uint32_t result = VCALL(decoder, 8, self->dc);
        if (owned)
            VCALL(decoder, 0x18, 1);
        CALL(GameFile_Destruct, &file);
        release_text(name_text);
        return result != 0 ? 4 : 0;
    }

    if (owned)
        VCALL(decoder, 0x18, 1);
    CALL(GameFile_Destruct, &file);
    CALL(String_Tidy, STACK_ARGS(String, 0), 1);
    return code;
}
