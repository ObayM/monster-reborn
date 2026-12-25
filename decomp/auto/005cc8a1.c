#include "../decomp.h"

/* CRT _setargv: builds argv from the command line */
GAME_FN(0x5cc8a1, CDECLCALL, uint32_t, Crt_SetArgv, (void)) {
    int32_t numargs, numchars;
    uint32_t p, str;
    if (GAME_VAR(uint32_t, 0xa59704) == 0) {
        CALL(Crt_InitMbCp);
    }
    WIN32(GetModuleFileNameA, 0, 0xa53b60, 0x104);
    str = Crt_CommandLine;
    GAME_VAR(uint32_t, 0xa539c0) = 0xa53b60;
    if (*(char *)str == 0) {
        str = 0xa53b60;
    }
    CALL(Crt_ParseCommandLine, str, 0, 0, &numargs, &numchars);
    p = CALL(Crt_Malloc, (uint32_t)(numchars + numargs * 4));
    if (p == 0) {
        CALL(Crt_FatalExit, 8);
    }
    CALL(Crt_ParseCommandLine, str, p, (uint32_t)(p + numargs * 4), &numargs, &numchars);
    GAME_VAR(uint32_t, 0xa539a8) = p;
    GAME_VAR(uint32_t, 0xa539a4) = (uint32_t)(numargs - 1);
    return (uint32_t)(numargs - 1);
}
