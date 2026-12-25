#include "../decomp.h"

/* Calls the drawing method with the display's back surface. */
GAME_FN(0x549060, THISCALL, uint32_t, Hook_DrawOnDisplay, (void *self, uint32_t value)) {
    void **vtbl = *(void ***)self;
    return CALL_THIS((uint32_t)vtbl[4], self, value + 0x120);
}
