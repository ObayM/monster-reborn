#include "../decomp.h"

GAME_FN(0x450440, THISCALL, uint32_t, ActivateEffect_Delete, (uint32_t self, uint8_t param)) {
    CALL(ActivateEffect_Destruct, self);
    if (param & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
