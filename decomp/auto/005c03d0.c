#include "../decomp.h"

GAME_FN(0x5c03d0, CDECLCALL, uint32_t, Sound_Play, (uint32_t a, int32_t b)) {
    if (Audio_IsReady == 0) {
        return 0;
    }
    if ((a & 0xf0000000) == 0x10000000) {
        return CALL(Sfx_Play, &a);
    }
    if ((a & 0xf0000000) != 0x20000000) {
        return 0;
    }
    if (b < 5) {
        b = 5;
    }
    return CALL(Music_Request, &a, &b);
}
