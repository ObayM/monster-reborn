#include "../decomp.h"

/* thin wrapper: loads a global object pointer into ECX and tail-calls a thiscall method on it */
GAME_FN(0x44ba00, CDECLCALL, uint32_t, sub_44ba00, (void)) {
    return CALL_THIS(AT_sub_44c320, GAME_VAR(uint32_t, 0x5f3280));
}
