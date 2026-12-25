#include "../decomp.h"

/* loads a fixed `this` (the global object at CardName_File) and tail-calls its thiscall method at GameFile_Construct */
GAME_FN(0x401db0, CDECLCALL, uint32_t, CardNameFile_Construct, (void)) {
    return CALL(GameFile_Construct, (void *)0x5f25a8);
}
