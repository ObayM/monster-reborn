#include "../decomp.h"

/* skips the program name in the command line and following whitespace (_wincmdln) */
GAME_FN(0x5cc790, CDECLCALL, uint8_t *, CmdLine_SkipProgramName, (void)) {
    uint8_t *p;
    uint8_t c;
    if (GAME_VAR(uint32_t, 0xa59704) == 0) {
        CALL(Crt_InitMbCp);
    }
    p = GAME_VAR(uint8_t *, ADDR(Crt_CommandLine));
    c = *p;
    if (c == 0x22) {
        for (;;) {
            c = p[1];
            p++;
            if (c == 0x22 || c == 0) break;
            if (CALL(Char_TestFlag4, (uint32_t)c) != 0) p++;
        }
        if (*p == 0x22) p++;
    } else if (c > 0x20) {
        do {
            p++;
        } while (*p > 0x20);
    }
    while (*p != 0 && *p <= 0x20) p++;
    return p;
}
