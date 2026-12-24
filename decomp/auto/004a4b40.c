#include "../decomp.h"

/* queries the device at this+0x64 using a screen DC and returns status 0/1/2 */
GAME_FN(0x4a4b40, THISCALL, uint32_t, sub_4a4b40, (uint8_t *self)) {
    uint32_t hdc = CALL_STD(GAME_VAR(uint32_t, 0x5da274), 0);
    if (hdc == 0) {
        return 1;
    };
    uint32_t result = 0;
    if (CALL_THIS(0x54d6a0, (void *)(self + 0x64), hdc) != 0) {
        result = 2;
    }
    CALL_STD(GAME_VAR(uint32_t, 0x5da270), 0, hdc);
    return result;
}
