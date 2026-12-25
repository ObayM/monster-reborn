#include "../decomp.h"

/* reads the screen depth (planes times bits per pixel) into Display_ColorDepth, retrying once after a second if it came out zero */
GAME_FN(0x4a60c0, CDECLCALL, uint32_t, Display_ReadColorDepth, (void)) {
    uint32_t hdc = WIN32(GetDC, 0);
    int32_t bits_pixel = (int32_t)WIN32(GetDeviceCaps, hdc, 0xe);
    int32_t planes = (int32_t)WIN32(GetDeviceCaps, hdc, 0xc);
    Display_ColorDepth = bits_pixel * planes;
    if (Display_ColorDepth == 0) {
        WIN32(Sleep, 1000);
        bits_pixel = (int32_t)WIN32(GetDeviceCaps, hdc, 0xe);
        planes = (int32_t)WIN32(GetDeviceCaps, hdc, 0xc);
        Display_ColorDepth = bits_pixel * planes;
    }
    return WIN32(ReleaseDC, 0, hdc);
}
