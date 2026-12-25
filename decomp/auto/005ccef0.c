#include "../decomp.h"

/* converts a bitmask of flags from one encoding to another */
GAME_FN(0x5ccef0, CDECLCALL, uint32_t, FloatControl_FromHardware, (uint32_t p)) {
    uint32_t r = 0;
    uint32_t t;
    if (p & 0x10) r = 1;
    if (p & 0x8) r |= 4;
    if (p & 0x4) r |= 8;
    if (p & 0x2) r |= 0x10;
    if (p & 0x1) r |= 0x20;
    if (p & 0x80000) r |= 2;
    t = p & 0x300;
    if (t != 0) {
        if (t == 0x100) r |= 0x400;
        else if (t == 0x200) r |= 0x800;
        else if (t == 0x300) r |= 0xc00;
    }
    t = p & 0x30000;
    if (t == 0) r |= 0x300;
    else if (t == 0x10000) r |= 0x200;
    if (p & 0x40000) r |= 0x1000;
    return r;
}
