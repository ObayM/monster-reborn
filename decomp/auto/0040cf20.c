#include "../decomp.h"

/* dispatches on mode bits in the byte at 0xa5506a; returns 1 if a handler ran */
GAME_FN(0x40cf20, CDECLCALL, uint32_t, sub_40cf20, (void)) {
    uint8_t b = GAME_VAR(uint8_t, 0xa5506a);
    if (b & 1) {
        switch ((b >> 1) & 0x7f) {
        case 1:
            CALL(sub_40cfa0);
            return 1;
        case 2:
            CALL(sub_40cfa0);
            return 1;
        case 3:
            CALL(sub_40d070);
            return 1;
        case 4:
            CALL(sub_40d550);
            return 1;
        case 5:
            CALL_CDECL(AT_sub_40d840);
            return 1;
        case 6:
            CALL(sub_40d900);
            return 1;
        }
    }
    return 0;
}
