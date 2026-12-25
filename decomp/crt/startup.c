/* Program entry and fatal exit */
#include "../decomp.h"

/* where the program starts: sets up the C library, then runs WinMain and exits with its answer */
GAME_FN(0x5c5e58, CDECLCALL, uint32_t, Crt_WinMainStartup, (void)) {
    uint32_t version = WIN32(GetVersion);
    uint32_t minor = version >> 8 & 0xff, major = version & 0xff;
    Crt_WinMinor = minor;
    Crt_WinMajor = major;
    Crt_WinVersion = major << 8 | minor;
    Crt_OsVersion = version >> 16;

    if (!CALL(Crt_HeapInit, 1)) CALL(Crt_FastErrorExit, 0x1c);
    if (!CALL(Crt_InitThreadData)) CALL(Crt_FastErrorExit, 0x10);
    CALL(Crt_IoInit);
    Crt_CommandLine = WIN32(GetCommandLineA);
    Env_RawBlock = CALL(GetEnvironmentStringsA_Copy);
    CALL(Crt_SetArgv);
    CALL(Environ_Setup);
    CALL(Crt_RunInitializers);

    struct { uint32_t size, reserved[10], flags; uint16_t show, reserved2; uint32_t reserved3[4]; } startup;
    startup.flags = 0;
    WIN32(GetStartupInfoA, &startup);
    uint32_t arguments = CALL(CmdLine_SkipProgramName);
    /* 10 is SW_SHOWDEFAULT, the flag bit means the caller gave a show command */
    uint32_t show = startup.flags & 1 ? startup.show : 10;
    return CALL(Crt_Exit, CALL(App_Main, WIN32(GetModuleHandleA, 0), 0, arguments, show));
}

/* the C library: shows a fatal error and ends the program */
GAME_FN(0x5c5f60, CDECLCALL, uint32_t, Crt_FatalExit, (int message)) {
    if (Crt_ErrorMode == 1) CALL(Crt_ErrorBanner);
    CALL(Runtime_ErrorReport, message);
    return CALL_CDECL(Crt_ExitFn, 0xff);
}

/* ends the process on a fatal error, after showing the error banner if asked to */
GAME_FN(0x5c5f85, CDECLCALL, uint32_t, Crt_FastErrorExit, (uint32_t message)) {
    if (Crt_ErrorMode == 1) CALL(Crt_ErrorBanner);
    CALL(Runtime_ErrorReport, message);
    return WIN32(ExitProcess, 0xff);
}
