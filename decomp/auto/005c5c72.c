#include "../decomp.h"

/* _beginthreadex-style thread start: allocates a 0x74-byte per-thread block, creates the thread suspended, then resumes it */
GAME_FN(0x5c5c72, CDECLCALL, uint32_t, Thread_Begin, (uint32_t arg1, uint32_t stackSize, uint32_t arg3)) {
    uint32_t err = 0;
    uint32_t h;
    uint8_t *blk = (uint8_t *)CALL(Crt_Calloc, 1, 0x74);
    if (blk) {
        CALL(Crt_InitPtd, blk);
        FIELD(uint32_t, blk, 0x48) = arg1;
        FIELD(uint32_t, blk, 0x4c) = arg3;
        h = WIN32(CreateThread, 0, stackSize, AT_Thread_StartRoutine, blk, 4, blk);
        FIELD(uint32_t, blk, 0x4) = h;
        if (h != 0) {
            if (WIN32(ResumeThread, h) != 0xffffffff) {
                return h;
            }
        }
        err = WIN32(GetLastError);
    }
    CALL(Crt_Free, blk);
    if (err != 0) {
        CALL(Errno_MapOsError, err);
    }
    return 0xffffffff;
}
