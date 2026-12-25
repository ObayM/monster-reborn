#include "../types/text_layout.h"

/* destructor: destroys member at +0x3cc, then runs the base cleanup on this */
GAME_FN(0x47b730, THISCALL, uint32_t, TextBox_Destruct, (TextBox *self)) {
    CALL(Surface_Destruct, &self->surface);
    return CALL(TextLayout_Destruct, self);
}
