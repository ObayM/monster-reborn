#include "../decomp.h"

/* tail-call into GameFile_Destruct with ECX pointing at the global object at CardDesc_File */
GAME_FN(0x401e50, CDECLCALL, uint32_t, CardDescFile_Destroy, (void)) {
    return CALL(GameFile_Destruct, (void *)0x5f2548);
}
