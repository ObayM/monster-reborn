#include "../decomp.h"

/* forwards the implicit this pointer and three stack arguments to sub_45aab0 */
GAME_FN(0x459570, THISCALL, uint32_t, sub_459570, (uint8_t *self, uint8_t *obj, uint8_t *st, const char *str)) {
    return CALL_THIS(0x45aab0, self, obj, st, str);
}
