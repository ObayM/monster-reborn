#include "../decomp.h"

GAME_FN(0x45af60, THISCALL, uint32_t, Holder_ReleaseSurface, (uint8_t *holder)) {
    return CALL(Canvas_Release, FIELD(void *, holder, 8));
}
