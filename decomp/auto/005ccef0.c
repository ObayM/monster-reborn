#include "../decomp.h"

/* converts x87 hardware control word bits back to the C runtime _controlfp-style flags */
GAME_FN(0x5ccef0, CDECLCALL, uint32_t, FloatControl_FromHardware, (uint32_t hw)) {
    uint32_t flags = 0;
    uint32_t mask;

    if (hw & 0x10) flags = 1;
    if (hw & 0x8) flags |= 4;
    if (hw & 0x4) flags |= 8;
    if (hw & 0x2) flags |= 0x10;
    if (hw & 0x1) flags |= 0x20;
    if (hw & 0x80000) flags |= 2;
    mask = hw & 0x300;
    if (mask != 0) {
        if (mask == 0x100) flags |= 0x400;
        else if (mask == 0x200) flags |= 0x800;
        else if (mask == 0x300) flags |= 0xc00;
    }
    mask = hw & 0x30000;
    if (mask == 0) flags |= 0x300;
    else if (mask == 0x10000) flags |= 0x200;
    if (hw & 0x40000) flags |= 0x1000;
    return flags;
}
