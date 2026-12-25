#include "../decomp.h"

/* thunk: calls thiscall method at 0x402440 with fixed object at CardId_File */
GAME_FN(0x402450, CDECLCALL, uint32_t, CardIdFile_Destroy, (void)) {
    return CALL_THIS(0x402440, (void *)0x5f2448);
}
