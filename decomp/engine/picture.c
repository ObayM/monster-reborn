/* Picture files: bitmap, OLE, Susie plug-ins */
#include "../types/picture.h"
#include "../pictures.h"
#include "../pixels.h"

GAME_EMPTY_INIT(0x546280, Picture_StaticInit1)

GAME_FN(0x5462b0, THISCALL, uint32_t, Picture_Construct, (Picture *self)) {
    self->vtbl = ADDR(Picture_Vtable);
    self->bmp_info = 0;
    self->bmp = 0;
    self->bmp_bits = 0;
    self->ole = 0;
    self->module = 0;
    self->bits_handle = 0;
    self->info_handle = 0;
    return (uint32_t)self;
}

GAME_DELETE(0x5462d0, Picture_Delete, Picture_Destruct)

/* sets the object's vtable pointer, then tail-calls the base initializer at Picture_Release */
GAME_FN(0x5462f0, THISCALL, uint32_t, Picture_Destruct, (Picture *self)) {
    self->vtbl = ADDR(Picture_Vtable);
    return CALL(Picture_Release, self);
}

/* Calls a helper and then tail-calls the next routine. */
GAME_FN(0x546300, CDECLCALL, uint32_t, PictureFactory_StaticInit, (void)) {
    CALL(PictureFactory_ConstructGlobal);
    return CALL(PictureFactory_AtExit);
}

/* thunk: tail-calls a thiscall method on the global object at PictureFactory_Global */
GAME_FN(0x546310, CDECLCALL, uint32_t, PictureFactory_ConstructGlobal, (void)) {
    return CALL(PictureFactory_Construct, &PictureFactory_Global);
}

/* registers the callback at PictureFactory_StaticDestruct with the loader/initializer at Exit_Register */
GAME_FN(0x546320, CDECLCALL, uint32_t, PictureFactory_AtExit, (void)) {
    return CALL(Exit_Register, AT_PictureFactory_StaticDestruct);
}

/* one-time flag setter that then destructs the global factory */
GAME_FN(0x546330, THISCALL, void, PictureFactory_StaticDestruct, (void *self)) {
    uint8_t *guard = &PictureFactory_Initialized;
    (void)self;

    if ((*guard & 1) == 0) {
        *guard |= 1;
        CALL(PictureFactory_Destruct, &PictureFactory_Global);
    }
}

/* Tries bitmap, OLE and plug-in in turn; nonzero if none took the file. */
GAME_FN(0x546350, THISCALL, uint32_t, Picture_Load, (Picture *self, uint32_t arg)) {
    if (VCALL(self, PICTURE_LOAD_BMP, arg) == 0) {
        return 0;
    }
    if (VCALL(self, PICTURE_LOAD_OLE, arg) == 0) {
        return 0;
    }
    return VCALL(self, PICTURE_LOAD_PLUGIN, arg) != 0;
}

/* Parses a BMP header from a stream and stores the pixel data pointer and end address */
typedef struct BmpLoader BmpLoader;

struct BmpLoader {
    uint32_t unknown_00; /* 0x00 */
    void *data;          /* 0x04 */
    uint8_t *bits;       /* 0x08 */
    uint32_t data_end;   /* 0x0c */
};
_Static_assert(offsetof(BmpLoader, data) == 0x04, "BmpLoader.data");
_Static_assert(offsetof(BmpLoader, bits) == 0x08 && offsetof(BmpLoader, data_end) == 0x0c, "BmpLoader");

GAME_FN(0x546390, THISCALL, uint32_t, Picture_LoadBmp, (BmpLoader *self, void *stream)) {
    self->data = (void *)VCALL(stream, 0x2c);

    uint32_t size = VCALL(stream, 0x30);

    if (size >= 0x36 && FIELD(uint16_t, self->data, 0) == 0x4d42) {
        self->bits = (uint8_t *)self->data + 0xe;
        self->data_end = (uint32_t)self->data + FIELD(uint32_t, self->data, 0xa);
        return 0;
    }

    self->data = NULL;
    return 1;
}

/* Wraps the source's memory in a stream and copies the picture into self->ole */
GAME_FN(0x5463e0, THISCALL, uint32_t, Picture_LoadOle, (Picture *self, void *src)) {
    uint32_t hGlobal = VCALL(src, 0x2c);
    uint32_t stream = (uint32_t)(uintptr_t)src;   /* the original reuses the argument */

    uint32_t hr = WIN32(CreateStreamOnHGlobal, hGlobal, 0, &stream);
    if ((int32_t)hr < 0) {
        VCALL(self, PICTURE_RELEASE);
        return 1;
    }

    uint32_t size = VCALL(src, 0x30);

    hr = WIN32(ord418, stream, size, 1, ADDR(Picture_IidIPicture), &self->ole);

    uint32_t stream_vtbl = FIELD(uint32_t, stream, 0);
    if ((int32_t)hr < 0) {
        CALL_STD(FIELD(uint32_t, stream_vtbl, 0x08), stream);
        VCALL(self, PICTURE_RELEASE);
        return 2;
    }

    CALL_STD(FIELD(uint32_t, stream_vtbl, 0x08), stream);
    return 0;
}

/* Text_Release() with the text taken as a number */
static void release_text(uint32_t text) {
    if (text != 0) {
        uint8_t *users = (uint8_t *)(text - 1);
        uint8_t count = *users;
        if (count == 0 || count == 0xff)
            CALL(Mem_Free, text - 1);
        else
            *users = count - 1;
    }
}

/* Loads the Susie plug-in in spi/if named after the file type. 1 if it can't read the file */
GAME_FN(0x546460, THISCALL, uint32_t, Picture_LoadPlugin, (Picture *self, uint8_t *file)) {
    String path = {0};
    String type = {0};
    String built = {0};
    String temp = {0};
    uint8_t allocator = (uint8_t)(uint32_t)file;

    type.alloc = allocator;
    CALL(String_Tidy, &type, 0);
    uint32_t extension = VCALL(file, 0x28, &built);
    CALL(String_AssignSub, &type, extension, 0, String_NoPosition);
    CALL(String_Tidy, &built, 1);

    path.alloc = allocator;
    CALL(String_Tidy, &path, 0);
    uint32_t prefix = CALL(String_ConcatCStrString, &temp, STR(0x5ecb40, "spi/if"), &type);
    uint32_t full = CALL(String_ConcatCStr, &built, prefix, STR(0x5ecb38, ".spi"));
    CALL(String_AssignSub, &path, full, 0, String_NoPosition);
    CALL(String_Tidy, &built, 1);
    CALL(String_Tidy, &temp, 1);
    CALL(Path_Normalize, &temp, &path);
    CALL(String_Tidy, &temp, 1);

    uint32_t filename = path.text ? (uint32_t)path.text : ADDR(String_Empty);
    uint32_t module = WIN32(LoadLibraryA, filename);
    self->module = module;
    if (!module) {
        CALL(String_Tidy, &path, 1);
        CALL(String_Tidy, &type, 1);
        return 1;
    }

    self->is_supported = WIN32(GetProcAddress, module, STR(0x5ecb2c, "IsSupported"));
    self->get_info = WIN32(GetProcAddress, module, STR(0x5ecb1c, "GetPictureInfo"));
    self->get_picture = WIN32(GetProcAddress, module, STR(0x5ecb10, "GetPicture"));
    self->file = (uint32_t)file;

    uint32_t size = VCALL(file, 0x30);
    if (size < 0x800) {
        CALL(String_Tidy, &path, 1);
        release_text((uint32_t)type.text);
        return 1;
    }

    uint32_t header = VCALL(file, 0x2c);
    uint32_t supported = CALL_STD(self->is_supported, 0, header);
    if (supported) {
        release_text((uint32_t)path.text);
        String_Reset(&path);
        release_text((uint32_t)type.text);
        return 0;
    }

    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, self, 0), PICTURE_RELEASE), self);
    release_text((uint32_t)path.text);
    String_Reset(&path);
    release_text((uint32_t)type.text);
    return 1;
}

/* produces two size outputs from one of three sources (cached size, COM-style getters, or a thiscall interface) */
GAME_FN(0x546720, THISCALL, uint32_t, Picture_GetSize, (Picture *self, uint32_t *width, uint32_t *height)) {
    if (self->bmp_info != 0) {
        *width = FIELD(uint32_t, self->bmp_info, 0x04);    /* biWidth */
        *height = FIELD(uint32_t, self->bmp_info, 0x08);   /* biHeight */
        return 0;
    }
    if (self->ole != 0) {
        uint32_t ole = self->ole;
        CALL_STD(VIRTUAL(ole, 0x18), ole, width);          /* IPicture::get_Width, in HIMETRIC */
        ole = self->ole;
        CALL_STD(VIRTUAL(ole, 0x1c), ole, height);         /* IPicture::get_Height */
        uint32_t hdc = WIN32(GetDC, 0);
        uint32_t dpi = WIN32(GetDeviceCaps, hdc, 0x58);
        uint32_t v = *width;
        *width = WIN32(MulDiv, v, dpi, 2540);              /* HIMETRIC per inch */
        dpi = WIN32(GetDeviceCaps, hdc, 0x5a);
        v = *height;
        *height = WIN32(MulDiv, v, dpi, 2540);
        WIN32(ReleaseDC, 0, hdc);
        return 0;
    }
    if (self->module != 0) {
        uint8_t *frame = (uint8_t *)guest_frame();
        uint32_t file = self->file;
        FIELD(uint32_t, frame, 0x08) = file;
        uint32_t r = CALL_THIS(VIRTUAL(file, 0x30), file, 1, (uint32_t)(frame + 0x0c));
        r = CALL_THIS(VIRTUAL(file, 0x2c), file, r);
        CALL_STD(self->get_info, r);
        *width = FIELD(uint32_t, frame, 0x14);
        *height = FIELD(uint32_t, frame, 0x18);
        return 0;
    }
    return 1;
}

/* resets state fields; releases the owned object, or frees the library and calls the virtual cleanup */
GAME_FN(0x546820, THISCALL, uint32_t, Picture_Release, (Picture *self)) {
    self->bmp_info = 0;
    self->bmp = 0;
    self->bmp_bits = 0;
    if (self->ole != 0) {
        uint32_t ole = self->ole;
        uint32_t r = CALL_STD(VIRTUAL(ole, 0x08), ole);    /* Release */
        self->ole = 0;
        return r != 0;
    }
    if (self->module != 0) {
        WIN32(FreeLibrary, self->module);
        self->module = 0;
    }
    CALL_THIS(VIRTUAL(self, 0x28), self);
    return 0;
}

/* frees the two LocalAlloc'd buffers at +0x28 and +0x2c and clears the pointers */
GAME_FN(0x546870, THISCALL, void, Picture_FreeBitmap, (Picture *self)) {
    if (self->bits_handle != 0) {
        WIN32(LocalFree, self->bits_handle);
        self->bits_handle = 0;
    }
    if (self->info_handle != 0) {
        WIN32(LocalFree, self->info_handle);
        self->info_handle = 0;
    }
}

/* copies a 24-bit bitmap into 32-bit pixels, bottom row first; 0 when it worked */
GAME_FN(0x5468a0, THISCALL, uint32_t, Picture_To32Bit, (Picture *self, uint8_t *dst, int pitch))
{
    uint8_t *info = (uint8_t *)self->bmp_info;
    if (!info) return 1;
    if (FIELD(uint32_t, info, 0x10) != 0) return 2;
    int bits = FIELD(uint16_t, info, 0xe);
    int w, h;
    VCALL(self, PICTURE_GET_SIZE, &w, &h);
    int stride = (w * bits / 8 + 3) & ~3;
    if (bits != 24) return 3;
    for (int y = h - 1; y >= 0; y--, dst += pitch) {
        uint8_t *from = (uint8_t *)self->bmp_bits + y * stride;
        for (int x = 0; x < w; x++) ((uint32_t *)dst)[x] = *(uint32_t *)(from + x * 3) & 0xffffff;
    }
    return 0;
}

/* draws a picture from a file on a device context, whichever way it was loaded:
 * a bitmap, an IPicture or the JPEG decoder. 1 if it worked */
GAME_FN(0x5469b0, THISCALL, uint32_t, Picture_DrawToDC, (Picture *self, uint32_t dc))
{
    int w, h;
    VCALL(self, PICTURE_GET_SIZE, &w, &h);
    uint32_t bmp_info = self->bmp_info, ole = self->ole;

    if (bmp_info) {
        uint32_t height = FIELD(uint32_t, bmp_info, 8), width = FIELD(uint32_t, bmp_info, 4);
        return WIN32(SetDIBitsToDevice, dc, 0, 0, width, height, 0, 0, 0, height, self->bmp_bits, bmp_info, 0) == 0;
    }

    if (ole) {
        int wide, tall;
        CALL_STD(VIRTUAL(ole, 0x18), ole, &wide);
        ole = self->ole;
        CALL_STD(VIRTUAL(ole, 0x1c), ole, &tall);
        ole = self->ole;
        return CALL_STD(VIRTUAL(ole, 0x20), ole, dc, 0, 0, w, h, 0, tall, wide, -tall, 0) != 0;
    }

    if (!self->module) return 1;
    VCALL(self, PICTURE_FREE_BITMAP);
    uint32_t file = self->file;
    uint32_t *bits = &self->bits_handle, *info = &self->info_handle;
    guest_shift(-20);
    uint32_t size = VCALL(file, 0x30);
    guest_shift(-4);
    uint32_t data = VCALL(file, 0x2c);
    guest_shift(24);
    if (CALL_STD(self->get_picture, data, size, 1, info, bits, 0, 0)) {
        VCALL(self, PICTURE_RELEASE);
        return 1;
    }
    uint32_t lock = IMPORT(LocalLock);
    uint32_t header = CALL_STD(lock, *info), pixels = CALL_STD(lock, *bits);
    uint32_t drawn = WIN32(SetDIBitsToDevice, dc, 0, 0, w, h, 0, 0, 0, h, pixels, header, 0);
    if (!drawn) VCALL(self, PICTURE_RELEASE);
    uint32_t unlock = IMPORT(LocalUnlock);
    CALL_STD(unlock, *info);
    CALL_STD(unlock, *bits);
    VCALL(self, PICTURE_FREE_BITMAP);
    return !drawn;
}

/* fills a 256-entry palette in dst: ten greys and their complements, the picture's own colors after them, the rest zeroed */
GAME_FN(0x546b50, THISCALL, uint32_t, Picture_GetPalette, (void *self, uint8_t *dst))
{
    uint8_t *src;
    uint16_t depth;
    uint32_t colors;
    uint32_t i;
    uint32_t end;
    uint32_t filled;
    uint32_t left;
    uint8_t *in;
    uint8_t *out;

    src = FIELD(uint8_t *, self, 8);
    if (!src) return 1;
    depth = *(uint16_t *)(src + 0xe);
    if (depth > 8) return 2;

    switch (depth) {
        case 1: colors = 2; break;
        case 2: colors = 4; break;
        case 4: colors = 0x10; break;
        case 8: colors = 0xec; break;
        default: colors = ORIG_STACK(uint32_t, 4); break;
    }

    for (i = 0; i < 10; i++) {
        uint8_t *front = dst + i * 4;
        uint8_t *back = dst + (i ^ 0xff) * 4;
        front[3] = 2;
        front[0] = (uint8_t)i;
        front[1] = 0;
        front[2] = 0;
        back[3] = 2;
        back[0] = (uint8_t)(~i);
        back[1] = 0;
        back[2] = 0;
    }

    end = colors + 0xa;
    filled = 0xa;
    if ((int32_t)end > 0xa) {
        left = end - 0xa;
        filled = left + 0xa;
        in = src + 0x29;
        out = dst + 0x29;
        do {
            out[2] = 5;
            out[-1] = in[1];
            out[0] = in[0];
            out[1] = in[-1];
            in += 4;
            out += 4;
        } while (--left != 0);
        if ((int32_t)filled >= 0xf6) return 0;
    }

    out = dst + filled * 4 + 1;
    left = 0xf6 - filled;
    do {
        out[2] = 0;
        out[-1] = 0;
        out[0] = 0;
        out[1] = 0;
        out += 4;
    } while (--left != 0);
    return 0;
}

/* constructor: allocates a 4-byte object (vtable PictureFactory_Vtable) and stores it with an ownership flag */
GAME_FN(0x546cb0, THISCALL, uint32_t, PictureFactory_Construct, (uint32_t *self))
{
    uint32_t *factory = (uint32_t *)CALL(Mem_Alloc, 4);
    if (factory) *factory = ADDR(PictureFactory_Vtable);
    else factory = NULL;
    FIELD(uint8_t, self, 4) = (factory != NULL);
    FIELD(uint32_t *, self, 8) = factory;
    *self = ADDR(PictureFactoryHolder_Vtable);
    return (uint32_t)self;
}

/* resets vtable pointer, then frees the owned sub-object if the flag at +4 is set */
GAME_FN(0x546ce0, THISCALL, void, PictureFactory_Destruct, (uint8_t *self))
{
    *(uint32_t *)self = ADDR(PictureFactoryHolder_Vtable);
    if (self[4] != 0) {
        CALL(Mem_Free, *(uint32_t *)(self + 8));
    }
}

GAME_DELETE(0x546d00, PictureFactory_Delete, PictureFactory_Destruct)

/* allocates and initializes a 0x30-byte PcT object */
GAME_FN(0x546d20, CDECLCALL, uint32_t, Picture_Create, (void)) {
    Picture *picture = (Picture *)(uintptr_t)CALL(Mem_Alloc, sizeof(Picture));
    if (picture == 0)
        return 0;
    picture->vtbl = ADDR(Picture_Vtable);
    picture->bmp_info = 0;
    picture->bmp = 0;
    picture->bmp_bits = 0;
    picture->ole = 0;
    picture->module = 0;
    picture->bits_handle = 0;
    picture->info_handle = 0;
    return (uint32_t)(uintptr_t)picture;
}

GAME_EMPTY_INIT(0x546d40, Picture_StaticInit2)
