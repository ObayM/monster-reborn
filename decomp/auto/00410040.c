#include "../decomp.h"

/* sets an object's vtable pointer */
GAME_FN(0x410040, THISCALL, void, Codec_Destruct, (void *self)) {
    FIELD(uint32_t, self, 0) = ADDR(Codec_Vtable);
}
