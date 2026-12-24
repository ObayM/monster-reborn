#include "../decomp.h"

/* destroys a 9-element array of 24-byte objects using VectorDtorIterator */
GAME_FN(0x463d50, THISCALL, uint32_t, ArrayDtor_463d50, (uint32_t ptr)) {
    return CALL_STD(0x5c3c2d, ptr, 0x18, 9, 0x4941c0);
}
