#include "../decomp.h"

/* calls Dialog_ConstructText with the incoming this pointer, then tail-forwards to Dialog_FreeTextAtExit */
GAME_FN(0x5bf500, THISCALL, uint32_t, DuelDialog_StaticInitText, (void *self)) {
    CALL(Dialog_ConstructText, self);
    return CALL(Dialog_FreeTextAtExit);
}
