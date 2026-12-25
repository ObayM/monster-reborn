#include "../decomp.h"

/* calls one helper with the incoming this pointer, then tail-calls another */
GAME_FN(0x545950, THISCALL, uint32_t, SpareTree_StaticInit, (uint32_t self)) {
    CALL(SpareTree_ConstructGlobal, self);
    return CALL_THIS(AT_SpareTree_AtExit, self);
}
