#include "../decomp.h"

/* stores the incoming this (ECX) into the 4-byte scratch slot it reserves, then calls the
   thiscall method at 0x545a20 on the object at 0x5f6dd8 with pointers into that slot */
GAME_FN(0x545960, THISCALL, uint32_t, sub_545960, (uint32_t this_)) {
    uint8_t local[4];
    *(uint32_t *)local = this_;
    return CALL_THIS(0x545a20, (void *)0x5f6dd8, &local[3], &local[2]);
}
