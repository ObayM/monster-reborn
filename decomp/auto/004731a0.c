#include "../decomp.h"

/* forwards to ScrollBar_Update on the incoming this pointer, discarding its result and returning 0 */
GAME_FN(0x4731a0, THISCALL, uint32_t, ListScrollBar_Update, (void *self)) {
    CALL(ScrollBar_Update, self);
    return 0;
}
