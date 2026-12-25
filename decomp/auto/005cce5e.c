#include "../decomp.h"

/* converts C runtime _controlfp-style bits (_MCW_PC/_MCW_RC/_MCW_IC/exception masks) to x87 hardware control word bits */
GAME_FN(0x5cce5e, CDECLCALL, uint32_t, FloatControl_ToHardware, (uint32_t flags)) {
    uint32_t hw = 0;
    uint32_t mask;

    if (flags & 1) hw = 0x10;
    if (flags & 4) hw |= 8;
    if (flags & 8) hw |= 4;
    if (flags & 0x10) hw |= 2;
    if (flags & 0x20) hw |= 1;
    if (flags & 2) hw |= 0x80000;
    mask = (flags & 0xffff) & 0xc00;
    if (mask != 0) {
        if (mask == 0x400) hw |= 0x100;
        else if (mask == 0x800) hw |= 0x200;
        else if (mask == 0xc00) hw |= 0x300;
    }
    mask = (flags & 0xffff) & 0x300;
    if (mask == 0) hw |= 0x20000;
    else if (mask == 0x200) hw |= 0x10000;
    if (flags & 0x1000) hw |= 0x40000;
    return hw;
}
