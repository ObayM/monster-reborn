/* Windows DIB sections and image loading */
#include "../types/dib.h"
#include "../types/display.h"
#include "../types/game_file.h"

/* queries the device at this+0x64 using a screen DC and returns status 0/1/2 */
GAME_FN(0x4a4b40, THISCALL, uint32_t, Display_TestScreenDC, (Display *self)) {
    uint32_t hdc = WIN32(GetDC, 0);
    if (hdc == 0) {
        return 1;
    }
    uint32_t result = 0;
    if (CALL(Stub_ReturnZero, &FIELD(uint32_t, self, 0x64), hdc) != 0) {
        result = 2;
    }
    WIN32(ReleaseDC, 0, hdc);
    return result;
}

/* returns the window's menu handle field if the window has a menu, else 0 */
GAME_FN(0x4a4b80, THISCALL, uint32_t, Window_GetShownMenu, (uint32_t *self)) {
    if (WIN32(GetMenu, self[0x38 / 4]) == 0) {
        return 0;
    }
    return self[0x20 / 4];
}

GAME_EMPTY_INIT(0x4a4ba0, Dib_StaticInit)

/* constructor: sets the vtable pointer and clears the bits, bitmap and memory DC */
GAME_FN(0x4a4bd0, THISCALL, void, Dib_Construct, (Dib *self)) {
    self->vtbl = ADDR(Dib_Vtable);
    self->bits = NULL;
    self->dc = 0;
    self->bitmap = 0;
}

GAME_DELETE(0x4a4bf0, Dib_Delete, Dib_Destruct)

/* sets the vtable pointer and tail-calls the base destructor */
GAME_FN(0x4a4c10, THISCALL, uint32_t, Dib_Destruct, (Dib *self)) {
    self->vtbl = ADDR(Dib_Vtable);
    return CALL(Dib_Release, self);
}

/* releases the memory DC and the bitmap a Dib holds, and clears the bits pointer */
GAME_FN(0x4a4c20, THISCALL, uint32_t, Dib_Release, (Dib *self)) {
    if (self->dc != 0) {
        WIN32(DeleteDC, self->dc);
        self->dc = 0;
    }
    if (self->bitmap != 0) {
        WIN32(DeleteObject, self->bitmap);
        self->bitmap = 0;
    }
    self->bits = NULL;
    return 0;
}

typedef struct {
    uint32_t biSize;          /* 0x00 */
    int32_t  biWidth;         /* 0x04 */
    int32_t  biHeight;        /* 0x08  negative for a top-down bitmap */
    uint16_t biPlanes;        /* 0x0c */
    uint16_t biBitCount;      /* 0x0e */
    uint32_t biCompression;   /* 0x10 */
    uint32_t biSizeImage;     /* 0x14 */
    int32_t  biXPelsPerMeter; /* 0x18 */
    int32_t  biYPelsPerMeter; /* 0x1c */
    uint32_t biClrUsed;       /* 0x20 */
    uint32_t biClrImportant;  /* 0x24 */
    uint32_t palette0;        /* 0x28 */
} LocalBitmapInfo;
_Static_assert(sizeof(LocalBitmapInfo) == 0x2c, "LocalBitmapInfo");

/* creates a top-down DIB surface and its memory DC; returns 0 on success, 1 on failure */
GAME_FN(0x4a4c50, THISCALL, uint32_t, Dib_Create, (Dib *self, int32_t width, int32_t height, uint32_t bitCount)) {
    LocalBitmapInfo bmi;
    uint32_t *zeroed = (uint32_t *)&bmi;
    uint32_t screenDc, bitmap, memDc;
    int i;

    CALL(Dib_Release, self);

    for (i = 0; i < 11; i++) {
        zeroed[i] = 0;
    }
    bmi.biSize = 0x28;
    bmi.biWidth = width;
    bmi.biHeight = (int32_t)(0u - (uint32_t)height);
    bmi.biPlanes = 1;
    bmi.biBitCount = (uint16_t)bitCount;
    bmi.biCompression = 0;

    screenDc = WIN32(GetDC, 0);
    if (screenDc == 0) {
        return 1;
    }

    bitmap = WIN32(CreateDIBSection, screenDc, (uint32_t)&bmi, 0, (uint32_t)&self->bits, 0, 0);
    self->bitmap = bitmap;
    WIN32(ReleaseDC, 0, screenDc);
    if (self->bitmap == NULL) {
        return 1;
    }

    self->width = width;
    self->height = height;
    self->bit_count = bitCount;
    memDc = WIN32(CreateCompatibleDC, 0);
    self->dc = memDc;
    WIN32(SelectObject, memDc, self->bitmap);
    return 0;
}

/* copies the size out of the Dib; returns 1 (and writes nothing) if it has no memory DC */
GAME_FN(0x4a4d30, THISCALL, uint32_t, Dib_GetSize, (Dib *self, uint32_t *outWidth, uint32_t *outHeight)) {
    if (self->dc == 0) {
        return 1;
    }
    *outWidth = self->width;
    *outHeight = self->height;
    return 0;
}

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

GAME_EMPTY_INIT(0x4a4fe0, FileFinder_StaticInit1)
