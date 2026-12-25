#include "../decomp.h"

/* CRT-style: find or allocate a free 0x24-byte ioinfo slot, lock it, return its index (or -1) */
GAME_FN(0x5cddef, CDECLCALL, int32_t, AllocIoSlot_5cddef, (void)) {
    int32_t result = -1;
    int32_t idx = 0;      /* local_8 */
    int32_t base = 0;     /* local_4 */
    uint32_t tbl = 0xa585c0;
    uint32_t p;

    CALL(CrtLock_5c646e, 0x12);
    for (;;) {
        p = GAME_VAR(uint32_t, tbl);
        if (p == 0) {
            uint32_t m = CALL(malloc_5c5b32, 0x480);
            if (m != 0) {
                uint32_t q = m;
                GAME_VAR(uint32_t, 0xa586c0) += 0x20;
                GAME_VAR(uint32_t, 0xa585c0 + idx * 4) = m;
                while (q < m + 0x480) {
                    FIELD(uint8_t, q, 4) = 0;
                    FIELD(uint32_t, q, 0) = 0xffffffff;
                    FIELD(uint32_t, q, 8) = 0;
                    FIELD(uint8_t, q, 5) = 10;
                    m = GAME_VAR(uint32_t, 0xa585c0 + idx * 4);
                    q += 0x24;
                }
                result = idx << 5;
                CALL(CRT_LockIndexed, result);
            }
            break;
        }
        {
            int found = 0;
            while (p < GAME_VAR(uint32_t, tbl) + 0x480) {
                if ((FIELD(uint8_t, p, 4) & 1) == 0) {
                    if (FIELD(uint32_t, p, 8) == 0) {
                        CALL(CrtLock_5c646e, 0x11);
                        if (FIELD(uint32_t, p, 8) == 0) {
                            CALL_STD(GAME_VAR(uint32_t, 0x5da1b8), p + 0xc);
                            FIELD(uint32_t, p, 8) += 1;
                        }
                        CALL(LeaveCriticalSectionByIndex_5c64cf, 0x11);
                    }
                    CALL_STD(GAME_VAR(uint32_t, 0x5da1fc), p + 0xc);
                    if ((FIELD(uint8_t, p, 4) & 1) == 0) {
                        FIELD(uint32_t, p, 0) = 0xffffffff;
                        result = (int32_t)(p - GAME_VAR(uint32_t, tbl)) / 0x24 + base;
                        if (result != -1) { found = 1; }
                        break;
                    }
                    CALL_STD(GAME_VAR(uint32_t, 0x5da1f8), p + 0xc);
                }
                p += 0x24;
            }
            if (found) break;
        }
        base += 0x20;
        tbl += 4;
        idx++;
        if ((int32_t)tbl >= (int32_t)0xa586c0) break;
    }
    CALL(LeaveCriticalSectionByIndex_5c64cf, 0x12);
    return result;
}
