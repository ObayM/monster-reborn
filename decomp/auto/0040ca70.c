#include "../decomp.h"

/* returns 1 if the object at global+0x1308 exists and its vtable[1] method returns nonzero */
GAME_FN(0x40ca70, CDECLCALL, uint32_t, Game_CheckObj1308_40ca70, (void)) {
    uint32_t base = GAME_VAR(uint32_t, 0x5f3280);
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
