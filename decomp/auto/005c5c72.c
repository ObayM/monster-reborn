#include "../decomp.h"

/* _beginthreadex-style thread start: allocates a 0x74-byte per-thread block, creates the thread suspended, then resumes it */
GAME_FN(0x5c5c72, CDECLCALL, uint32_t, Thread_Begin, (uint32_t arg1, uint32_t stackSize, uint32_t arg3)) {
    uint32_t err = 0;
    uint32_t h;
    uint8_t *blk = (uint8_t *)CALL(calloc_5c50f2, 1, 0x74);
    if (blk) {
        CALL(sub_5c6da0, blk);
        FIELD(uint32_t, blk, 0x48) = arg1;
        FIELD(uint32_t, blk, 0x4c) = arg3;
        h = CALL_STD(GAME_VAR(uint32_t, 0x5da150), 0, stackSize, AT_CrtThreadStart_5c5ce9, blk, 4, blk);
        FIELD(uint32_t, blk, 0x4) = h;
        if (h != 0) {
            if (CALL_STD(GAME_VAR(uint32_t, 0x5da154), h) != 0xffffffff) {
                return h;
            }
        }
        err = CALL_STD(GAME_VAR(uint32_t, 0x5da1b0));
    }
    CALL(CrtFree_5c50aa, blk);
    if (err != 0) {
        CALL(DosMapErr_5c84a0, err);
    }
    return 0xffffffff;
}
