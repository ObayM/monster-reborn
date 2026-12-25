#include "../decomp.h"

/* where the program starts: sets up the C library, then runs WinMain and exits with its answer */
GAME_FN(0x5c5e58, CDECLCALL, uint32_t, Crt_WinMainStartup, (void)) {
    uint32_t version = WIN32(GetVersion);
    uint32_t minor = version >> 8 & 0xff, major = version & 0xff;
    GAME_VAR(uint32_t, 0xa539a0) = minor;
    GAME_VAR(uint32_t, 0xa5399c) = major;
    GAME_VAR(uint32_t, 0xa53998) = major << 8 | minor;
    GAME_VAR(uint32_t, 0xa53994) = version >> 16;
    if (!CALL(Crt_HeapInit, 1)) CALL(Crt_FastErrorExit, 0x1c);
    if (!CALL(Crt_InitThreadData)) CALL(Crt_FastErrorExit, 0x10);
    CALL(Crt_IoInit);
    Crt_CommandLine = WIN32(GetCommandLineA);
    Env_RawBlock = CALL(GetEnvironmentStringsA_Copy);
    CALL(Crt_SetArgv);
    CALL(Environ_Setup);
    CALL(Crt_RunInitializers);

    struct { uint32_t size, unused[10], flags; uint16_t show, unused2; uint32_t unused3[4]; } startup;
    startup.flags = 0;
    WIN32(GetStartupInfoA, &startup);
    uint32_t arguments = CALL(CmdLine_SkipProgramName);
    int show = startup.flags & 1 ? startup.show : 10;
    return CALL(Crt_Exit, CALL(App_Main, WIN32(GetModuleHandleA, 0), 0, arguments, show));
}
