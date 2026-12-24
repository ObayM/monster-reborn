#include "../decomp.h"

/* caches screen pixel count (bits-per-pixel * planes... actually planes*bitspixel) into a global, retrying once after a delay if zero */
GAME_FN(0x4a60c0, CDECLCALL, uint32_t, Display_CachePixelDepth_4a60c0, (void)) {
    uint32_t hdc = CALL_STD(GAME_VAR(uint32_t, 0x5da274), 0);
    int32_t a = (int32_t)CALL_STD(GAME_VAR(uint32_t, 0x5da034), hdc, 0xe);
    int32_t b = (int32_t)CALL_STD(GAME_VAR(uint32_t, 0x5da034), hdc, 0xc);
    int32_t v = a * b;
    GAME_VAR(int32_t, 0x5eca08) = v;
    if (v == 0) {
        CALL_STD(GAME_VAR(uint32_t, 0x5da1ec), 1000);
        a = (int32_t)CALL_STD(GAME_VAR(uint32_t, 0x5da034), hdc, 0xe);
        b = (int32_t)CALL_STD(GAME_VAR(uint32_t, 0x5da034), hdc, 0xc);
        GAME_VAR(int32_t, 0x5eca08) = a * b;
    }
    return CALL_STD(GAME_VAR(uint32_t, 0x5da270), 0, hdc);
}
