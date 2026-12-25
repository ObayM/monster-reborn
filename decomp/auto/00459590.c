#include "../types/text_layout.h"

/* true while the layout is not in the middle of parsing */
GAME_FN(0x459590, THISCALL, uint32_t, TextLayout_IsNotParsing, (TextLayout *self)) {
    return self->parsing == 0;
}
