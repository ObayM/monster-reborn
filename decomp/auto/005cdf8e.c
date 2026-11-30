#include "../decomp.h"

/* CRT _free_osfhnd: clear the OS handle for a lowio fd, resetting std handle if needed */
GAME_FN(0x5cdf8e, CDECLCALL, int32_t, CRT_FreeOsfhnd_5cdf8e, (uint32_t fh)) {
    if (fh < GAME_VAR(uint32_t, 0xa586c0)) {
        uint32_t idx = (uint32_t)((int32_t)fh >> 5);
        uint32_t off = (fh & 0x1f) * 0x24;
        uint32_t base = GAME_VAR(uint32_t, 0xa585c0 + idx * 4);
        if ((FIELD(uint8_t, base + off, 4) & 1) && FIELD(int32_t, base + off, 0) != -1) {
            if (GAME_VAR(int32_t, 0x5f0ee4) == 1) {
                uint32_t h;
                int doit = 1;
                if (fh == 0) h = 0xfffffff6;
                else if (fh == 1) h = 0xfffffff5;
                else if (fh == 2) h = 0xfffffff4;
                else doit = 0;
                if (doit) CALL_STD(GAME_VAR(uint32_t, 0x5da0b0), h, 0);
            }
            base = GAME_VAR(uint32_t, 0xa585c0 + idx * 4);
            FIELD(uint32_t, base + off, 0) = 0xffffffff;
            return 0;
        }
    }
    *(uint32_t *)CALL_CDECL(0x5c8513) = 9;
    *(uint32_t *)CALL_CDECL(0x5c851c) = 0;
    return -1;
}
