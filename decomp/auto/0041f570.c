#include "../types/chain_mark.h"

/* true while any chain mark on screen is still animating */
GAME_FN(0x41f570, CDECLCALL, uint32_t, ChainMarks_IsAnimating, (void)) {
    Vector *marks = &ChainMarks_Instance->marks;
    SharedRef *mark = (SharedRef *)marks->first;
    while (mark != (SharedRef *)marks->last) {
        if ((uint8_t)VCALL(mark->obj, CHAINMARK_IS_ANIMATING)) {
            return 1;
        }
        mark++;
    }
    return 0;
}
