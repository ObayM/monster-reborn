#include "../decomp.h"

/* tail-call thunk: forwards to a thiscall method on the global object at CardIndex_File */
GAME_FN(0x401df0, CDECLCALL, uint32_t, CardIndexFile_Construct, (void)) {
    return CALL(GameFile_Construct, (void *)0x5f2578);
}
