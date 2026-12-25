#include "../decomp.h"

/* queries the device at this+0x64 using a screen DC and returns status 0/1/2 */
GAME_FN(0x4a4b40, THISCALL, uint32_t, Display_TestScreenDC, (uint8_t *self)) {
    uint32_t hdc = WIN32(GetDC, 0);
    if (hdc == 0) {
        return 1;
    };
    uint32_t result = 0;
    if (CALL(Stub_ReturnZero, (void *)(self + 0x64), hdc) != 0) {
        result = 2;
    }
    WIN32(ReleaseDC, 0, hdc);
    return result;
}
