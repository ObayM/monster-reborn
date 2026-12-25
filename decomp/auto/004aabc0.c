#include "../types/canvas.h"
#include "../types/game_file.h"
#include "../pictures.h"
#include "../pixels.h"
#include "../types/surface.h"

/* lets go of a string held in one of the 16-byte by-value buffers */
static void release_string(uint32_t *string)
{
    Text_Release((void *)(uintptr_t)string[1]);
}

/* lets go of both strings and passes the error on */
static uint32_t release_and_return(uint32_t *ending, uint32_t *name, uint32_t why)
{
    CALL(String_Tidy, ending, 1);
    CALL(String_Tidy, name, 1);
    return why;
}

/* reads the file and makes the surface its size (kind is what the new surface is for). 0 if it worked */
static uint32_t read_picture(Surface *self, CanvasRef *picture, uint32_t *name, uint32_t kind)
{
    uint32_t copy[4] = { 0 };
    CALL(CanvasRef_Construct, picture);
    CALL(Canvas_SetUseDib, picture->canvas, 1);
    guest_shift(-0x14);   /* the copy is made where the arguments go */
    CALL(String_CopyConstruct, copy, name);
    guest_shift(0x14);
    uint32_t error = CALL(ImageLoader_Load, picture, copy[0], copy[1], copy[2], copy[3], 0);
    if (!error) {
        uint32_t w, h;
        CALL(Canvas_GetSize, picture->canvas, &w, &h);
        if (!VCALL(self, SURFACE_CREATE, w, h, kind, 0)) return 0;
        error = 4;
    }
    CALL(CanvasRef_Destruct, picture);
    return error;
}

/* the same with the decoder that writes straight into the surface */
static uint32_t decode(Surface *self, uint32_t decoder, void *file)
{
    uint32_t w, h;
    if (VCALL(decoder, 0x00, file)) return 2;
    if (VCALL(decoder, 0x04, &w, &h)) return 3;
    if (VCALL(self, SURFACE_CREATE, w, h, 0, 0)) return 4;
    uint32_t dc = CALL(Surface_GetDC, self);
    if (!dc) return 5;
    uint32_t error = VCALL(decoder, 0x08, dc);
    CALL(Surface_ReleaseDC, self);
    if (error) return 6;
    if (VCALL(decoder, 0x10)) return 7;
    CALL(Surface_ClearAlphaRect, self);
    return 0;
}

/* loads a picture file into the surface. 0 if it worked, or if the name is "#notdefined#" */
GAME_FN(0x4aabc0, THISCALL, uint32_t, Surface_Load,
    (Surface *self, uint32_t name0, uint32_t name1, uint32_t name2, uint32_t name3, uint32_t unused))
{
    uint32_t name[4] = { name0, name1, name2, name3 };
    uint32_t ending[4] = { 0 };

    if (!CALL(String_CompareCStr, name, STR(0x5eca34, "#notdefined#"))) {
        CALL(String_Tidy, name, 1);
        return 0;
    }

    FIELD(uint8_t, ending, 0) = ORIG_STACK(uint8_t, 0x13);
    CALL(String_Tidy, ending, 0);
    uint32_t made[4];
    uint32_t extension = CALL(Path_GetExtension, made, name);
    CALL(String_AssignSub, ending, extension, 0, String_NoPosition);
    CALL(String_Tidy, made, 1);
    CALL(String_MakeLower, ending);

    if (!CALL(String_CompareCStr, ending, ADDR(Canvas_YgaExtension))) {   /* yga */
        uint32_t copy[4] = { name[0] & 0xff };
        guest_shift(-0x10);
        CALL(String_Tidy, copy, 0);
        CALL(String_AssignSub, copy, name, 0, String_NoPosition);
        guest_shift(0x10);
        uint32_t error = CALL(Surface_LoadWithAlpha, self, copy[0], copy[1], copy[2], copy[3]);
        if (!error) {
            VCALL(self, SURFACE_SET_KEY_FROM_PIXEL, 0, 0);
            self->has_alpha = 1;
        }
        return release_and_return(ending, name, error);
    }

    if (self->wants_alpha) {
        CanvasRef picture;
        uint32_t error = read_picture(self, &picture, name, 1);
        if (!error) {
            CALL(Blit_DispatchByMode, self, &picture, 0, 0, 0, 0, 0);
            self->has_alpha = 1;
            CALL(Surface_ApplyKeyColor, self);
            CALL(CanvasRef_Destruct, &picture);
        }
        release_string(ending);
        release_string(name);
        return error;
    }

    if (FIELD(uint32_t, CALL(ThreadTable_GetDisplay), 0x94) == 2) {
        CanvasRef picture;
        uint32_t error = read_picture(self, &picture, name, 0);
        if (error) return release_and_return(ending, name, error);
        CALL(Blit_DispatchByMode, self, &picture, 0, 0, 0, 0, 0);
        self->palette_picture = 1;
        CALL(CanvasRef_Destruct, &picture);
    } else {
        GameFile file;
        CALL(GameFile_Construct, &file);
        uint32_t error = CALL(GameFile_LoadInSearchPaths, &file, name) ? 1 : 0;
        if (!error) {
            uint32_t decoders = Surface_DecoderFactory;
            uint32_t decoder = CALL_THIS(VIRTUAL(decoders, 0), decoders);
            error = decode(self, decoder, &file);
            if (decoder) CALL_THIS(VIRTUAL(decoder, 0x18), decoder, 1);
        }
        CALL(GameFile_Destruct, &file);
        if (error) return release_and_return(ending, name, error);
    }

    self->has_alpha = 0;
    CALL(Surface_ApplyKeyColor, self);
    release_string(ending);
    release_string(name);
    return 0;
}
