#include "../decomp.h"

/* returns 1 if the string pointer at this+0xe4 is non-NULL and points to a non-empty string */
GAME_FN(0x4595a0, THISCALL, uint32_t, TextLayout_HasMoreText, (uint32_t self)) {
    const char *s = (const char *)FIELD(uint32_t, self, 0xe4);
    if (s != 0 && *s != '\0') {
        return 1;
    }
    return 0;
}
