#include "../decomp.h"

/* scans the per-slot flag table; returns 1 if some active slot matches the first mask but not the second */
GAME_FN(0x5bedd0, CDECLCALL, uint32_t, sub_5bedd0, (void)) {
    uint32_t i = 1;
    uint32_t p = 0xa53cce;
    do {
        if (GAME_VAR(uint8_t, p) != 0) {
            uint32_t a = CALL_CDECL(0x4024e0, i);
            uint32_t b = CALL_CDECL(0x5bea60);
            if (((a & b) & 0xffff) != 0) {
                uint32_t c = CALL_CDECL(0x4024e0, i);
                uint32_t d = CALL_CDECL(0x5bea40);
                if (((c & d) & 0xffff) == 0) {
                    return 1;
                }
            }
        }
        p += 2;
        i++;
    } while ((int32_t)p < 0xa54582);
    return 0;
}
