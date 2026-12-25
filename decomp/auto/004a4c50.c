#include "../types/dib.h"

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
