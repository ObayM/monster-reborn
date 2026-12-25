#include "../types/canvas.h"
#include "../types/dib.h"
#include "../pixels.h"

/* Text_Release() with the text taken as a number */
static void release_text(uint32_t text) {
    if (text != 0) {
        uint8_t users = *(uint8_t *)(text - 1);
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, text - 1);
        } else {
            *(uint8_t *)(text - 1) = (uint8_t)(users - 1);
        }
    }
}

/* Packed image, DIB or bitmap file depending on the name and mode. */
GAME_FN(0x496ca0, THISCALL, uint32_t, Canvas_Load, (Canvas *self, uint32_t path_alloc, uint32_t path_text, uint32_t path_length, uint32_t path_room, uint32_t flag)) {
    /* the string arguments, in the four words they are passed as */
    uint32_t path[4];
    uint32_t extension[4];
    uint32_t copy[4];
    uint32_t scratch[5];
    Dib dib;
    uint32_t dims[2];
    uint32_t loaded;
    uint32_t result;

    path[0] = path_alloc; path[1] = path_text; path[2] = path_length; path[3] = path_room;

    CALL(Canvas_Release, self);
    extension[0] = 0; extension[1] = 0; extension[2] = 0; extension[3] = 0;
    *(uint8_t *)&extension[0] = (uint8_t)flag;
    CALL(String_Tidy, extension, 0);
    result = CALL(Path_GetExtension, scratch, path);
    CALL(String_AssignSub, extension, result, 0, String_NoPosition);
    CALL(String_Tidy, scratch, 1);
    CALL(String_MakeLower, extension);

    const char *packed = (const char *)ADDR(Canvas_YgaExtension);
    uint32_t packed_length = 0;
    while (packed[packed_length] != 0) packed_length++;

    if (CALL(String_CompareSub, extension, 0, extension[2], ADDR(Canvas_YgaExtension), packed_length) == 0) {
        copy[0] = (uint8_t)path[0]; copy[1] = 0; copy[2] = 0; copy[3] = 0;
        CALL(String_Tidy, copy, 0);
        CALL(String_AssignSub, copy, (uint32_t)path, 0, String_NoPosition);
        loaded = CALL(Canvas_LoadPacked, self, copy[0], copy[1], copy[2], copy[3]);
        if (loaded == 0) {
            CALL(Canvas_SetKeyFromPixel, self, 0, 0);
            self->loaded = 1;
            self->has_alpha = 1;
        }
        goto cleanup;
    }

    if (self->use_dib != 0) {
        copy[0] = (uint8_t)path[0]; copy[1] = 0; copy[2] = 0; copy[3] = 0;
        CALL(String_Tidy, copy, 0);
        CALL(String_AssignSub, copy, (uint32_t)path, 0, String_NoPosition);
        loaded = CALL(Canvas_LoadIntoDib, self, copy[0], copy[1], copy[2], copy[3]);
        if (loaded == 0) {
            CALL(Canvas_SetKeyFromPixel, self, 0, 0);
            if ((uint8_t)flag != 0) {
                uint32_t screen = CALL(ThreadTable_GetCanvasDisplay) + 0x64;
                uint32_t dc = CALL(Canvas_GetDC, self);
                if (CALL(Stub_ReturnZero, screen, dc) == 0) {
                    uint32_t display = CALL(ThreadTable_GetCanvasDisplay);
                    CALL(Display_TestScreenDC, display);
                }
            }
            self->loaded = 1;
        }
        goto cleanup;
    }

    CALL(Dib_Construct, &dib);
    copy[0] = 0; copy[1] = 0; copy[2] = 0; copy[3] = 0;
    CALL(String_CopyConstruct, copy, (uint32_t)path);
    result = CALL(Dib_Load, &dib, copy[0], copy[1], copy[2], copy[3], 0x20);
    if (result != 0) {
        CALL(Dib_Destruct, &dib);
            CALL(String_Tidy, extension, 1);
        CALL(String_Tidy, path, 1);
        return 1;
    }
    result = CALL(Dib_GetSize, &dib, (uint32_t)&dims[0], (uint32_t)&dims[1]);
    if (result != 0) {
        CALL(Dib_Destruct, &dib);
        CALL(String_Tidy, extension, 1);
        CALL(String_Tidy, path, 1);
        return 2;
    }
    CALL(Canvas_Create, self, dims[0], dims[1]);
    if (dib.dc == 0) {
        CALL(Dib_Destruct, &dib);
        release_text(extension[1]);
        extension[1] = 0; extension[2] = 0; extension[3] = 0;
        release_text(path[1]);
        return 3;
    }
    if ((uint8_t)flag != 0) {
        uint32_t screen = CALL(ThreadTable_GetCanvasDisplay) + 0x64;
        uint32_t dc = CALL(Canvas_GetDC, self);
        if (CALL(Stub_ReturnZero, screen, dc) == 0) {
            uint32_t display = CALL(ThreadTable_GetCanvasDisplay);
            CALL(Display_TestScreenDC, display);
        }
    }
    {
        uint32_t *dst = (uint32_t *)CALL(Canvas_GetPixels, self);
        uint32_t *src = (uint32_t *)dib.bits;
        uint32_t count = (dims[0] * dims[1]) & 0x3fffffff;
        for (uint32_t i = 0; i < count; i++)
            dst[i] = src[i];
    }
    CALL(Canvas_ClearAlpha, self);
    self->loaded = 1;
    CALL(Canvas_SetKeyFromPixel, self, 0, 0);
    CALL(Dib_Destruct, &dib);
    release_text(extension[1]);
    extension[1] = 0; extension[2] = 0; extension[3] = 0;
    release_text(path[1]);
    return 0;

cleanup:
    CALL(String_Tidy, extension, 1);
    CALL(String_Tidy, path, 1);
    return loaded;
}
