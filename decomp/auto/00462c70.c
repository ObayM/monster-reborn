#include "../decomp.h"

/* initializes 9-element array of 0x18-byte objects at self, then zeroes fields 0xd8..0xe0 */
GAME_FN(0x462c70, THISCALL, void *, UndoRing_Construct, (void *self)) {
    CALL(Array_ConstructEach, self, 0x18, 9, AT_Vector_Construct, AT_Vector_FreeEntries);
    FIELD(uint32_t, self, 0xdc) = 0;
    FIELD(uint32_t, self, 0xe0) = 0;
    FIELD(uint32_t, self, 0xd8) = 0;
    return self;
}
