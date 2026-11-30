#include "../decomp.h"

/* returns the byte global at 0xa5374c (only AL is written; upper EAX bits are untouched) */
GAME_FN(0x494030, CDECLCALL, uint8_t, sub_494030, (void)) {
    return GAME_VAR(uint8_t, 0xa5374c);
}
