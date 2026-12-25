#include "../decomp.h"

/* checks whether a pointer member of the object points to a non-empty string */
GAME_FN(0x47be40, THISCALL, uint32_t, JapaneseText_HasMoreText, (uint8_t *self)) {
    uint8_t *p = FIELD(uint8_t *, self, -0x2e0);
    if (p != NULL && *p != '\0') {
        return 1;
    }
    return 0;
}
