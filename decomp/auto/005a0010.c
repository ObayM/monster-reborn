#include "../decomp.h"

/* returns 0x1000 or 0 depending on a mode code (12..15) and a flag; high bits of EAX are kept as the original leaves them */
GAME_FN(0x5a0010, CDECLCALL, uint32_t, sub_5a0010, (uint32_t param_1, uint32_t param_2)) {
    uint32_t idx = param_2 - 12;
    uint32_t r;
    if (idx > 3) {
        return idx & 0xffff0000u;
    }
    if (idx == 2 || idx == 3) {
        return 0x1000;
    }
    if (idx == 1) {
        r = CALL_CDECL(0x547ce0);
        if (r == 0) {
            return 0;
        }
    }
    {
        uint32_t flag = (uint8_t)(~GAME_VAR(uint8_t, 0xa54e5c)) & 1;
        r = param_1;
        if (param_1 == flag) {
            r = CALL_CDECL(0x547ce0);
            if (r == 0) {
                return 0;
            }
        }
        return (r & 0xffff0000u) | 0x1000;
    }
}
