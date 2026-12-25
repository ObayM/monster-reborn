#include "../decomp.h"

/* checks a flag and global mode, then calls a handler with a value derived from the object */
GAME_FN(0x589e60, CDECLCALL, uint16_t, sub_589e60, (uint8_t *p)) {
    uint16_t w;
    uint32_t ecx;
    uint32_t eax;
    uint32_t r;

    if ((FIELD(uint8_t, p, 4) & 4) != 0) {
        return 0;
    }
    if (GAME_VAR(uint8_t, Ask_RunStep) != 0x80) {
        return 0;
    }

    w = FIELD(uint16_t, p, 2);
    eax = w & 1u;
    ecx = (w >> 1) & 0x1fu;
    eax <<= 4;
    ecx += eax;

    eax = 1u << (ecx & 31u);
    eax ^= 0x07e007e0u;

    r = CALL(Field_ReturnToHandBy, p, eax);
    return (r & 0xffff0000u) | 0x7fu;
}
