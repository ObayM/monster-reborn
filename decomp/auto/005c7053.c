#include "../decomp.h"

/* CRT doexit(code, quick, retcaller): runs atexit/onexit tables, then exits the process */
GAME_FN(0x5c7053, CDECLCALL, uint32_t, Crt_DoExit, (uint32_t code, int32_t quick, int32_t retcaller)) {
    CALL(Crt_LockExit);
    if (GAME_VAR(uint32_t, 0xa539d0) == 1) {
        uint32_t proc = WIN32(GetCurrentProcess);
        WIN32(TerminateProcess, proc, code);
    }
    GAME_VAR(uint32_t, 0xa539cc) = 1;
    Crt_ExitFlag = (uint8_t)retcaller;
    if (quick == 0) {
        if (Exit_TableStart != 0) {
            uint32_t *p = (uint32_t *)(Exit_TableEnd - 4);
            while ((uint32_t)p >= Exit_TableStart) {
                uint32_t fn = *p;
                if (fn != 0) {
                    CALL_CDECL(fn);
                }
                p--;
            }
        }
        CALL(Crt_CallAllPtrs, 0x5eb400, 0x5eb408);
    }
    CALL(Crt_CallAllPtrs, 0x5eb40c, 0x5eb414);
    if (retcaller != 0) {
        return CALL(Crt_UnlockExit);
    }
    GAME_VAR(uint32_t, 0xa539d0) = 1;
    return WIN32(ExitProcess, code);
}
