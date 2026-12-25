#include "../decomp.h"

/* destructor: resets vtable, runs member cleanup, releases owned object at +0x214 if flagged, then base destructor */
GAME_FN(0x547880, THISCALL, uint32_t, sub_547880, (void *self)) {
    FIELD(uint32_t, self, 0) = STR(0x5dc914, "`xT");
    CALL(sub_5479e0, self);
    if (FIELD(uint8_t, self, 0x210) != 0) {
        void *obj = FIELD(void *, self, 0x214);
        if (obj != NULL) {
            CALL_THIS(FIELD(uint32_t, FIELD(void *, obj, 0), 0x24), obj, 1);
        }
    }
    return CALL(InitVtable_548fb0, self);
}
