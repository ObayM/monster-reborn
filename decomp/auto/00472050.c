#include "../decomp.h"

/* returns a pointer stored at this+0x1c, or a default object when null */
GAME_FN(0x472050, THISCALL, uint8_t*, TextInput_GetText, (uint8_t *self)) {
    uint8_t *p = FIELD(uint8_t *, self, 0x1c);
    if (p == NULL) {
        p = (uint8_t *)ADDR(String_Empty);
    }
    return p;
}
