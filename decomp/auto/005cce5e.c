#include "../decomp.h"

/* converts C runtime _controlfp-style bits (_MCW_PC/_MCW_RC/_MCW_IC/exception masks) to x87 hardware control word bits */
GAME_FN(0x5cce5e, CDECLCALL, uint32_t, FloatControl_ToHardware, (uint32_t param_1)) {
    uint32_t r = 0;
    uint32_t t;
    if (param_1 & 1) r = 0x10;
    if (param_1 & 4) r |= 8;
    if (param_1 & 8) r |= 4;
    if (param_1 & 0x10) r |= 2;
    if (param_1 & 0x20) r |= 1;
    if (param_1 & 2) r |= 0x80000;
    t = (param_1 & 0xffff) & 0xc00;
    if (t != 0) {
        if (t == 0x400) r |= 0x100;
        else if (t == 0x800) r |= 0x200;
        else if (t == 0xc00) r |= 0x300;
    }
    t = (param_1 & 0xffff) & 0x300;
    if (t == 0) r |= 0x20000;
    else if (t == 0x200) r |= 0x10000;
    if (param_1 & 0x1000) r |= 0x40000;
    return r;
}
