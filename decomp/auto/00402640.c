#include "../decomp.h"

/* tail-call thunk: invokes thiscall routine CardPropFile_ConstructImpl on global object CardProp_File */
GAME_FN(0x402640, CDECLCALL, uint32_t, CardPropFile_Construct, (void)) {
    return CALL_THIS(0x402440, (uint32_t)&CardProp_File);
}
