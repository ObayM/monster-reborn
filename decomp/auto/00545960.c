#include "../decomp.h"

/* stores the incoming this (ECX) into the 4-byte scratch slot it reserves, then calls the
   thiscall method at SpareTree_Construct on the object at SpareTree_Global with pointers into that slot */
GAME_FN(0x545960, THISCALL, uint32_t, SpareTree_ConstructGlobal, (uint32_t this_)) {
    uint8_t local[4];
    *(uint32_t *)local = this_;
    return CALL(SpareTree_Construct, (void *)0x5f6dd8, &local[3], &local[2]);
}
