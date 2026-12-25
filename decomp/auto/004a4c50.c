#include "../decomp.h"

typedef struct {
    uint32_t unk0;     /* 0x00 */
    void *bits;        /* 0x04  DIB bits pointer, written by CreateDIBSection */
    int32_t width;     /* 0x08 */
    int32_t height;    /* 0x0c */
    uint32_t bitCount; /* 0x10 */
    void *bitmap;      /* 0x14  HBITMAP */
    void *memDC;       /* 0x18  HDC of the memory DC */
} GdiSurface;
_Static_assert(offsetof(GdiSurface, bits) == 4 && offsetof(GdiSurface, width) == 8 &&
               offsetof(GdiSurface, height) == 0xc && offsetof(GdiSurface, bitCount) == 0x10 &&
               offsetof(GdiSurface, bitmap) == 0x14 && offsetof(GdiSurface, memDC) == 0x18, "GdiSurface");

typedef struct {
    uint32_t biSize;          /* 0x00 */
    int32_t  biWidth;         /* 0x04 */
    int32_t  biHeight;        /* 0x08 */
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
GAME_FN(0x4a4c50, THISCALL, uint32_t, Surface_CreateDIB, (GdiSurface *self, int32_t width, int32_t height, uint32_t bitCount)) {
    LocalBitmapInfo bmi;
    uint32_t *p = (uint32_t *)&bmi;
    uint32_t hdc, hbmp, memdc;
    int i;

    CALL(Gfx_ReleaseDCAndObject, self);

    for (i = 0; i < 11; i++) p[i] = 0;

    bmi.biSize = 0x28;
    bmi.biWidth = width;
    bmi.biHeight = (int32_t)(0u - (uint32_t)height);
    bmi.biPlanes = 1;
    bmi.biBitCount = (uint16_t)bitCount;
    bmi.biCompression = 0;

    hdc = CALL_STD(GAME_VAR(uint32_t, 0x5da274), 0);
    if (hdc == 0) {
        return 1;
    }

    hbmp = CALL_STD(GAME_VAR(uint32_t, 0x5da040), hdc, (uint32_t)&bmi, 0, (uint32_t)&self->bits, 0, 0);
    self->bitmap = (void *)hbmp;
    CALL_STD(GAME_VAR(uint32_t, 0x5da270), 0, hdc);
    if (self->bitmap == NULL) {
        return 1;
    }

    self->width = width;
    self->height = height;
    self->bitCount = bitCount;
    memdc = CALL_STD(GAME_VAR(uint32_t, 0x5da044), 0);
    self->memDC = (void *)memdc;
    CALL_STD(GAME_VAR(uint32_t, 0x5da048), memdc, (uint32_t)self->bitmap);
    return 0;
}
