#include "../decomp.h"

/* CRT doexit(code, quick, retcaller): runs atexit/onexit tables, then exits the process */
GAME_FN(0x5c7053, CDECLCALL, uint32_t, Crt_DoExit, (uint32_t code, int32_t quick, int32_t retcaller)) {
    CALL(Crt_LockExit);
    if (Crt_ExitDone == 1) {
        uint32_t process = WIN32(GetCurrentProcess);
        WIN32(TerminateProcess, process, code);
    }
    Crt_Exiting = 1;
    Crt_ExitFlag = (uint8_t)retcaller;
    if (quick == 0) {
        if (Exit_TableStart != 0) {
            for (uint32_t *entry = (uint32_t *)(Exit_TableEnd - 4); (uint32_t)entry >= Exit_TableStart; entry--) {
                uint32_t fn = *entry;
                if (fn != 0)
                    CALL_CDECL(fn);
            }
        }
        CALL(Crt_CallAllPtrs, ADDR(Crt_ExitPtrsA), ADDR(Crt_ExitPtrsAEnd));
    }
    CALL(Crt_CallAllPtrs, ADDR(Crt_ExitPtrsB), ADDR(Crt_ExitPtrsBEnd));
    if (retcaller != 0)
        return CALL(Crt_UnlockExit);
    Crt_ExitDone = 1;
    return WIN32(ExitProcess, code);
}
