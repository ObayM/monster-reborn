#include "../decomp.h"

/* thin wrapper: loads a global object pointer into ECX and tail-calls a thiscall method on it */
GAME_FN(0x44ba00, CDECLCALL, uint32_t, DuelField_UpdateMusic, (void)) {
    return CALL_THIS(AT_DuelField_PlayMusic, (uint32_t)DuelField_Instance);
}
