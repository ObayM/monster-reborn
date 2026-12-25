#include "../decomp.h"

/* sets ECX to the fixed object at CardPack_File and tail-calls 0x402440 */
GAME_FN(0x402530, CDECLCALL, uint32_t, CardPackFile_Destroy, (void)) {
    return CALL_THIS(0x402440, (void *)0x5f23d8);
}
