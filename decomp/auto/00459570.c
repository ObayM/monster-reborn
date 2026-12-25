#include "../types/text_layout.h"

/* forwards the implicit this pointer and three stack arguments to TextLayout_SetUpFont */
GAME_FN(0x459570, THISCALL, uint32_t, TextLayout_ForwardSetupFont, (TextLayout *self, uint8_t *obj, uint8_t *style, const char *text)) {
    return CALL(TextLayout_SetUpFont, self, obj, style, text);
}
