#include "../types/canvas.h"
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

/* lets go of the decoder and closes the file */
static void close_decoder(GameFile *file, uint32_t decoder) {
    if (decoder != 0)
        VCALL(decoder, 0x18, 1);
    CALL(GameFile_Destruct, file);
}

/* the same, and the name that came by value goes away too */
static uint32_t give_up(GameFile *file, uint32_t decoder, String *name, uint32_t code) {
    close_decoder(file, decoder);
    CALL(String_Tidy, name, 1);
    return code;
}

/* Loads a picture file into the canvas. 0 when that worked, else 1 to 4 for the step that failed (0 also when
 * the fourth method of the decoder returns 0). The four words after self are a String passed by value. */
GAME_FN(0x497080, THISCALL, uint32_t, Canvas_LoadIntoDib,
        (Canvas *self, uint32_t name_alloc, uint8_t *name_text, uint32_t name_length, uint32_t name_room)) {
    _Alignas(16) GameFile file;

    CALL(GameFile_Construct, &file);
    CALL(GameFile_LoadInSearchPaths, &file, STACK_ARGS(String, 0));

    uint32_t factory = Surface_DecoderFactory;
    uint32_t decoder = VCALL(factory, 0);

    if (VCALL(decoder, 0, &file) != 0)
        return give_up(&file, decoder, STACK_ARGS(String, 0), 1);

    uint32_t width, height;
    if (VCALL(decoder, 4, &width, &height) != 0)
        return give_up(&file, decoder, STACK_ARGS(String, 0), 2);

    if (CALL(Canvas_Create, self, width, height) != 0)
        return give_up(&file, decoder, STACK_ARGS(String, 0), 3);

    uint32_t vtable = FIELD(uint32_t, decoder, 0);
    uint32_t bounds = CALL(Canvas_GetBounds, self);
    uint32_t pitch = FIELD(uint32_t, bounds, 8) << 2;
    uint32_t pixels = CALL(Canvas_GetPixels, self);
    if (CALL_THIS(FIELD(uint32_t, vtable, 0xc), decoder, pixels, pitch) == 0)
        return give_up(&file, decoder, STACK_ARGS(String, 0), 0);

    vtable = FIELD(uint32_t, decoder, 0);
    uint32_t dc = CALL(Canvas_GetDC, self);
    if (CALL_THIS(FIELD(uint32_t, vtable, 8), decoder, dc) != 0) {
        close_decoder(&file, decoder);
        release_text(name_text);
        return 4;
    }

    CALL(Canvas_ClearAlpha, self);
    close_decoder(&file, decoder);
    release_text(name_text);
    return 0;
}
