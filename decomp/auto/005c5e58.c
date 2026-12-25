#include "../decomp.h"

/* where the program starts: sets up the C library, then runs WinMain and exits with its answer */
GAME_FN(0x5c5e58, CDECLCALL, uint32_t, WinMainCRTStartup_5c5e58, (void)) {
    uint32_t version = CALL_STD(GAME_VAR(uint32_t, 0x5da13c));
    uint32_t minor = version >> 8 & 0xff, major = version & 0xff;
    GAME_VAR(uint32_t, 0xa539a0) = minor;
    GAME_VAR(uint32_t, 0xa5399c) = major;
    GAME_VAR(uint32_t, 0xa53998) = major << 8 | minor;
    GAME_VAR(uint32_t, 0xa53994) = version >> 16;
    if (!CALL(CrtHeapInit_5ca249, 1)) CALL(sub_5c5f85, 0x1c);
    if (!CALL(CrtInitThreadData_5c6d4c)) CALL(sub_5c5f85, 0x10);
    CALL(_ioinit_5cb459);
    GAME_VAR(uint32_t, 0xa59710) = CALL_STD(GAME_VAR(uint32_t, 0x5da140));
    GAME_VAR(uint32_t, 0xa53920) = CALL(GetEnvironmentStringsA_Copy);
    CALL(_setargv_5cc8a1);
    CALL(SetupEnviron_5cc7e8);
    CALL(sub_5c7004);

    struct { uint32_t size, unused[10], flags; uint16_t show, unused2; uint32_t unused3[4]; } startup;
    startup.flags = 0;
    CALL_STD(GAME_VAR(uint32_t, 0x5da144), &startup);
    uint32_t arguments = CALL(sub_5cc790);
    int show = startup.flags & 1 ? startup.show : 10;
    return CALL(sub_5c7031, CALL(InitOptions_411b50, CALL_STD(GAME_VAR(uint32_t, 0x5da078), 0), 0, arguments, show));
}
