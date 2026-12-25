#include "../decomp.h"

/* the C library's raise(): calls the handler set for a signal */
GAME_FN(0x5ce6b8, CDECLCALL, int, Signal_Raise, (int signal)) {
    uint32_t *slot;
    uint32_t thread = 0, saved_info = 0, saved_code = 0;
    int locked = 1, error = 0;

    switch (signal) {
    case 2:  slot = &GAME_VAR(uint32_t, 0xa53c8c); break;  /* SIGINT */
    case 15: slot = &GAME_VAR(uint32_t, 0xa53c98); break;  /* SIGTERM */
    case 21: slot = &GAME_VAR(uint32_t, 0xa53c90); break;  /* SIGBREAK */
    case 22: slot = &GAME_VAR(uint32_t, 0xa53c94); break;  /* SIGABRT */
    case 4:  /* SIGILL, SIGFPE, SIGSEGV keep per-thread actions and pass extra state */
    case 8:
    case 11:
        thread = CALL(Crt_GetPtd);
        slot = (uint32_t *)(CALL(Signal_FindAction, signal, FIELD(uint32_t, thread, 0x50)) + 8);
        locked = 0;
        error = 1;
        break;
    default:
        return -1;
    }

    uint32_t handler = *slot;
    if (locked) CALL(Crt_Lock, 1);

    if (handler == 1) {  /* SIG_IGN */
        if (locked) CALL(Crt_Unlock, 1);
        return 0;
    }
    if (handler == 0) {  /* SIG_DFL */
        if (locked) CALL(Crt_Unlock, 1);
        CALL(Crt_QuickExit, 3);
    }

    if (error) {
        saved_info = FIELD(uint32_t, thread, 0x54);
        FIELD(uint32_t, thread, 0x54) = 0;
    }
    if (signal == 8) {
        saved_code = FIELD(uint32_t, thread, 0x58);
        FIELD(uint32_t, thread, 0x58) = 0x8c;
        for (int i = GAME_VAR(int, ADDR(Except_FirstMathEntry));
             i < GAME_VAR(int, ADDR(Except_FirstMathEntry)) + GAME_VAR(int, ADDR(Except_MathEntryCount));
             i++)
            FIELD(uint32_t, FIELD(uint32_t, thread, 0x50), i * 12 + 8) = 0;
    } else {
        *slot = 0;
    }
    if (locked) CALL(Crt_Unlock, 1);

    if (signal == 8) CALL_CDECL(handler, 8, FIELD(uint32_t, thread, 0x58));
    else CALL_CDECL(handler, signal);

    if (error) FIELD(uint32_t, thread, 0x54) = saved_info;
    if (signal == 8) FIELD(uint32_t, thread, 0x58) = saved_code;
    return 0;
}
