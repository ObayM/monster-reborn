#include "../decomp.h"

/* CRT _setargv: builds argv from the command line */
GAME_FN(0x5cc8a1, CDECLCALL, uint32_t, Crt_SetArgv, (void)) {
    int32_t numargs, numchars;
    uint8_t *path = (uint8_t *)0xa53b60;
    uint8_t *text, *buffer;

    if (GAME_VAR(uint32_t, 0xa59704) == 0) {
        CALL(Crt_InitMbCp);
    }
    WIN32(GetModuleFileNameA, 0, path, 260);
    text = (uint8_t *)Crt_CommandLine;
    GAME_VAR(uint32_t, 0xa539c0) = (uint32_t)path;
    if (*(char *)text == 0) {
        text = path;
    }
    CALL(Crt_ParseCommandLine, text, 0, 0, &numargs, &numchars);
    buffer = (uint8_t *)CALL(Crt_Malloc, numchars + numargs * 4);
    if (buffer == 0) {
        CALL(Crt_FatalExit, 8);
    }
    CALL(Crt_ParseCommandLine, text, (uint32_t *)buffer, buffer + numargs * 4, &numargs, &numchars);
    GAME_VAR(uint32_t, 0xa539a8) = (uint32_t)buffer;
    GAME_VAR(uint32_t, 0xa539a4) = numargs - 1;
    return (uint32_t)(numargs - 1);
}
