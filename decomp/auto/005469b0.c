#include "../types/picture.h"
#include "../pictures.h"
#include "../pixels.h"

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
