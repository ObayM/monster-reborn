#include "../decomp.h"

/* if field 0x34 is zero and handle at 0x38 is set, ask the owner object (0x4) via vtable[0x68] about it; clear the handle if it returns 0 */
GAME_FN(0x4ab9d0, THISCALL, void, Surface_ReleaseDC, (void *self)) {
    if (FIELD(int, self, 0x34) == 0) {
        int h = FIELD(int, self, 0x38);
        if (h != 0) {
            uint32_t *obj = FIELD(uint32_t *, self, 0x4);
            if (obj != NULL) {
                uint32_t r = CALL_STD(((uint32_t *)obj[0])[0x68 / 4], obj, h);
                if (r == 0) {
                    FIELD(uint32_t, self, 0x38) = r;
                }
            }
        }
    }
}
