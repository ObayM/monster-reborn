#include "../pictures.h"

/* a string's destructor, written out */
static void let_go(uint32_t *string)
{
    uint8_t *text = (uint8_t *)(uintptr_t)string[1];
    if (!text) return;
    if (text[-1] == 0 || text[-1] == 0xff) CALL(Mem_Free, text - 1);
    else text[-1]--;
}

static uint32_t failed(uint32_t *ending, uint32_t *name, uint32_t why)
{
    CALL(String_Tidy, ending, 1);
    CALL(String_Tidy, name, 1);
    return why;
}

/* reads the file and makes the surface its size (kind is what the new surface is for). 0 if it worked */
static uint32_t read_picture(uint8_t *self, uint32_t *picture, uint32_t *name, uint32_t kind)
{
    uint32_t copy[4] = { 0 }, w, h;
    CALL(CanvasRef_Construct, picture);
    CALL(Canvas_SetUseDib, picture[2], 1);
    guest_shift(-0x14);   /* the copy is made where the arguments go */
    CALL(String_CopyConstruct, copy, name);
    guest_shift(0x14);
    uint32_t error = CALL(ImageLoader_Load, picture, copy[0], copy[1], copy[2], copy[3], 0);
    if (!error) {
        CALL(Canvas_GetSize, picture[2], &w, &h);
        if (!CALL_THIS(VIRTUAL(self, 0xe0), self, w, h, kind, 0)) return 0;
        error = 4;
    }
    CALL(CanvasRef_Destruct, picture);
    return error;
}

/* the same with the decoder that writes straight into the surface */
static uint32_t decode(uint8_t *self, uint32_t decoder, uint32_t *file)
{
    uint32_t w, h;
    if (CALL_THIS(VIRTUAL(decoder, 0), decoder, file)) return 2;
    if (CALL_THIS(VIRTUAL(decoder, 4), decoder, &w, &h)) return 3;
    if (CALL_THIS(VIRTUAL(self, 0xe0), self, w, h, 0, 0)) return 4;
    uint32_t pixels = CALL(Surface_GetDC, self);
    if (!pixels) return 5;
    uint32_t error = CALL_THIS(VIRTUAL(decoder, 8), decoder, pixels);
    CALL(Surface_ReleaseDC, self);
    if (error) return 6;
    if (CALL_THIS(VIRTUAL(decoder, 0x10), decoder)) return 7;
    CALL(Surface_ClearAlphaRect, self);
    return 0;
}

/* loads a picture file into the surface. 0 if it worked, or if the name is "#notdefined#" */
GAME_FN(0x4aabc0, THISCALL, uint32_t, Surface_Load, (uint8_t *self, uint32_t name0, uint32_t name1, uint32_t name2, uint32_t name3, uint32_t unused))
{
    uint32_t name[4] = { name0, name1, name2, name3 }, ending[4] = { 0 }, made[4], error;
    if (!CALL(String_CompareCStr, name, STR(0x5eca34, "#notdefined#"))) {
        CALL(String_Tidy, name, 1);
        return 0;
    }
    FIELD(uint8_t, ending, 0) = ORIG_STACK(uint8_t, 0x13);
    CALL(String_Tidy, ending, 0);
    uint32_t found = CALL(Path_GetExtension, made, name);
    CALL(String_AssignSub, ending, found, 0, String_NoPosition);
    CALL(String_Tidy, made, 1);
    CALL(String_MakeLower, ending);
    if (!CALL(String_CompareCStr, ending, 0x5ec968)) {   /* yga */
        uint32_t copy[4] = { name[0] & 0xff };
        guest_shift(-0x10);
        CALL(String_Tidy, copy, 0);
        CALL(String_AssignSub, copy, name, 0, String_NoPosition);
        guest_shift(0x10);
        error = CALL(Surface_LoadWithAlpha, self, copy[0], copy[1], copy[2], copy[3]);
        if (!error) {
            CALL_THIS(VIRTUAL(self, 0x64), self, 0, 0);
            self[0x78] = 1;
        }
        return failed(ending, name, error);
    }
    if (self[0x79]) {
        uint32_t picture[3];
        error = read_picture(self, picture, name, 1);
        if (!error) {
            CALL(Blit_DispatchByMode, self, picture, 0, 0, 0, 0, 0);
            self[0x78] = 1;
            CALL(Surface_ApplyKeyColor, self);
            CALL(CanvasRef_Destruct, picture);
        }
        let_go(ending);
        let_go(name);
        return error;
    }
    if (FIELD(uint32_t, CALL(ThreadTable_GetDisplay), 0x94) == 2) {
        uint32_t picture[3];
        error = read_picture(self, picture, name, 0);
        if (error) return failed(ending, name, error);
        CALL(Blit_DispatchByMode, self, picture, 0, 0, 0, 0, 0);
        self[0x30] = 1;
        CALL(CanvasRef_Destruct, picture);
    } else {
        uint32_t file[12];
        CALL(GameFile_Construct, file);
        error = CALL(GameFile_LoadInSearchPaths, file, name) ? 1 : 0;
        if (!error) {
            uint32_t decoders = Surface_DecoderFactory, decoder = CALL_THIS(VIRTUAL(decoders, 0), decoders);
            error = decode(self, decoder, file);
            if (decoder) CALL_THIS(VIRTUAL(decoder, 0x18), decoder, 1);
        }
        CALL(GameFile_Destruct, file);
        if (error) return failed(ending, name, error);
    }
    self[0x78] = 0;
    CALL(Surface_ApplyKeyColor, self);
    let_go(ending);
    let_go(name);
    return 0;
}
