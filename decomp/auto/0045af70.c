#include "../decomp.h"

/* forwards to the object stored at holder+8; callers only use the returned flag */
GAME_FN(0x45af70, THISCALL, uint8_t, Holder_GetFlag, (uint8_t *holder)) {
    return (uint8_t)CALL(Canvas_IsLoaded, FIELD(void *, holder, 8));
}
