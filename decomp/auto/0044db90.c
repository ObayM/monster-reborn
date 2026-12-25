#include "../decomp.h"

/* notifies subobject at +0x410 and then dispatches vtable slot 0x18 on the subobject at +0x248 */
GAME_FN(0x44db90, THISCALL, uint32_t, DuelField_Exit, (uint32_t self, uint32_t unused)) {
    uint32_t obj = FIELD(uint32_t, self, 0xc);
    CALL(KeyBindings_IgnoreUntilUpdate, (void *)(obj + 0x410));
    obj = FIELD(uint32_t, self, 0xc);
    uint32_t vptr = FIELD(uint32_t, obj, 0x248);
    (void)unused;
    return CALL_THIS(FIELD(uint32_t, vptr, 0x18), (void *)(obj + 0x248));
}
