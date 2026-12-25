#include "../decomp.h"

/* thread start in the style of _beginthreadex: allocates the per-thread block, creates the thread suspended, then resumes it */
GAME_FN(0x5c5c72, CDECLCALL, uint32_t, Thread_Begin, (uint32_t startRoutine, uint32_t stackSize, uint32_t arg)) {
    uint32_t err = 0;
    uint8_t *ptd = (uint8_t *)CALL(Crt_Calloc, 1, 0x74);
    if (ptd) {
        CALL(Crt_InitPtd, ptd);
        FIELD(uint32_t, ptd, 0x48) = startRoutine;
        FIELD(uint32_t, ptd, 0x4c) = arg;
        uint32_t thread = WIN32(CreateThread, 0, stackSize, AT_Thread_StartRoutine, ptd, 4, ptd);
        FIELD(uint32_t, ptd, 0x4) = thread;
        if (thread != 0 && WIN32(ResumeThread, thread) != 0xffffffff) return thread;
        err = WIN32(GetLastError);
    }
    CALL(Crt_Free, ptd);
    if (err != 0) CALL(Errno_MapOsError, err);
    return 0xffffffff;
}
