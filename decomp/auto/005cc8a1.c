#include "../decomp.h"

/* CRT _setargv: builds argv from the command line */
GAME_FN(0x5cc8a1, CDECLCALL, uint32_t, Crt_SetArgv, (void)) {
    int32_t numargs, numchars;
    uint8_t *path = (uint8_t *)ADDR(Crt_ProgramPathBuffer);
    uint8_t *text, *buffer;

    if (Codepage_InitGuard == 0) {
        CALL(Crt_InitMbCp);
    }
    WIN32(GetModuleFileNameA, 0, path, 260);
    text = (uint8_t *)Crt_CommandLine;
    Crt_Argv = (uint32_t)path;
    if (*(char *)text == 0) {
        text = path;
    }
    CALL(Crt_ParseCommandLine, text, 0, 0, &numargs, &numchars);
    buffer = (uint8_t *)CALL(Crt_Malloc, numchars + numargs * 4);
    if (buffer == 0) {
        CALL(Crt_FatalExit, 8);
    }
    CALL(Crt_ParseCommandLine, text, (uint32_t *)buffer, buffer + numargs * 4, &numargs, &numchars);
    Crt_ArgvAnsi = (uint32_t)buffer;
    Crt_Argc = numargs - 1;
    return (uint32_t)(numargs - 1);
}
