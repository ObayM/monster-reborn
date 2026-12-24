#include "../decomp.h"

/* returns whether the object has a non-null pointer at +4 and the check at 0x55eef0 succeeds */
GAME_FN(0x4a6cb0, THISCALL, uint32_t, Object_Check_4a6cb0, (void *self)) {
    if (FIELD(uint32_t, self, 0x04) == 0) {
        return 0;
    }
    return CALL_CDECL(0x55eef0) != 0;
}
