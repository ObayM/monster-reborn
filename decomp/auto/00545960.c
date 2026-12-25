#include "../decomp.h"

/* stores the incoming this (ECX) into a 4-byte scratch slot, then constructs the global
   SpareTree with pointers into that slot */
GAME_FN(0x545960, THISCALL, uint32_t, SpareTree_ConstructGlobal, (uint32_t self)) {
    uint8_t slot[4];
    *(uint32_t *)slot = self;
    return CALL(SpareTree_Construct, &SpareTree_Global, &slot[3], &slot[2]);
}
