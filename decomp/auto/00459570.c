#include "../decomp.h"

/* forwards the implicit this pointer and three stack arguments to TextLayout_SetUpFont */
GAME_FN(0x459570, THISCALL, uint32_t, TextLayout_ForwardSetupFont, (uint8_t *self, uint8_t *obj, uint8_t *st, const char *str)) {
    return CALL(TextLayout_SetUpFont, self, obj, st, str);
}
