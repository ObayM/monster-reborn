#include "../decomp.h"

/* calls three virtual methods on this: slot 0x14(), then slot 0x1c(arg), then slot 0x18(arg) */
GAME_FN(0x46f7a0, THISCALL, uint32_t, CardInfo_DrawParts, (void **self, uint32_t arg)) {
    CALL_THIS(((uint32_t *)*self)[0x14 / 4], self);
    CALL_THIS(((uint32_t *)*self)[0x1c / 4], self, arg);
    return CALL_THIS(((uint32_t *)*self)[0x18 / 4], self, arg);
}
