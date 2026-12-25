#include "../decomp.h"

/* returns 1 if the object at global+0x1308 exists and its vtable[1] method returns nonzero */
GAME_FN(0x40ca70, CDECLCALL, uint32_t, Selection_IsOpen, (void)) {
    uint32_t base = (uint32_t)DuelField_Instance;
    uint32_t obj = FIELD(uint32_t, base, 0x1308);
    if (obj != 0) {
        uint32_t vtbl = FIELD(uint32_t, obj, 0);
        uint32_t r = CALL_THIS(FIELD(uint32_t, vtbl, 4), obj);
        if ((r & 0xff) != 0) {
            return 1;
        }
    }
    return 0;
}
