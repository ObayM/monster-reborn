#include "../decomp.h"

/* makes room for the dialog's text and has it freed when the program exits */
GAME_FN(0x5bf500, THISCALL, uint32_t, DuelDialog_StaticInitText, (void *self)) {
    CALL(Dialog_ConstructText, self);
    return CALL(Dialog_FreeTextAtExit);
}
