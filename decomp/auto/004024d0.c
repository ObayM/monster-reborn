#include "../decomp.h"

/* tail-calls the method at 0x402440 on the global object at CardIntId_File */
GAME_FN(0x4024d0, CDECLCALL, uint32_t, CardIntIdFile_Destroy, (void)) {
    return CALL_THIS(0x402440, (void *)0x5f2410);
}
