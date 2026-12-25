#include "../decomp.h"

/* CRT-style: find or allocate a free 0x24-byte ioinfo slot, lock it, return its index (or -1).
 * Each entry: 0 the OS handle, 4 flags with bit 0 in use, 8 users of the critical section at 0xc. */
GAME_FN(0x5cddef, CDECLCALL, int32_t, CRT_AllocIoSlot, (void)) {
    int32_t result = -1;
    int32_t idx = 0;                                   /* which slot of the block table */
    int32_t blockBase = 0;                             /* fd of the first entry in that block */
    uint32_t *slot = (uint32_t *)ADDR(Lowio_Blocks);   /* the block table entry being looked at */

    CALL(Crt_Lock, 0x12);
    for (;;) {
        uint32_t block = *slot;
        if (block == 0) {
            block = CALL(Crt_Malloc, 0x480);
            if (block != 0) {
                uint32_t entry = block;
                Lowio_HandleCount += 0x20;
                *slot = block;
                while (entry < *slot + 0x480) {
                    FIELD(uint8_t, entry, 4) = 0;
                    FIELD(uint32_t, entry, 0) = 0xffffffff;
                    FIELD(uint32_t, entry, 8) = 0;
                    FIELD(uint8_t, entry, 5) = 10;
                    entry += 0x24;
                }
                result = blockBase;
                CALL(CRT_LockIndexed, result);
            }
            break;
        }
        uint32_t entry = block;
        while (entry < *slot + 0x480) {
            if ((FIELD(uint8_t, entry, 4) & 1) == 0) {
                if (FIELD(uint32_t, entry, 8) == 0) {
                    CALL(Crt_Lock, 0x11);
                    if (FIELD(uint32_t, entry, 8) == 0) {
                        WIN32(InitializeCriticalSection, entry + 0xc);
                        FIELD(uint32_t, entry, 8) += 1;
                    }
                    CALL(Crt_Unlock, 0x11);
                }
                WIN32(EnterCriticalSection, entry + 0xc);
                if ((FIELD(uint8_t, entry, 4) & 1) == 0) {
                    FIELD(uint32_t, entry, 0) = 0xffffffff;
                    result = (int32_t)(entry - *slot) / 0x24 + blockBase;
                    break;
                }
                WIN32(LeaveCriticalSection, entry + 0xc);
            }
            entry += 0x24;
        }
        if (result != -1) break;
        blockBase += 0x20;
        slot++;
        idx++;
        if (idx == 0x40) break;
    }
    CALL(Crt_Unlock, 0x12);
    return result;
}
