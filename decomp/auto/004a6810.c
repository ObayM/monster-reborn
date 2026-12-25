#include "../decomp.h"

/* unacquires and releases the DirectInput device at +0x20c after calling WindowHandlers_RemoveForCurrentThread on this+0x208 */
GAME_FN(0x4a6810, THISCALL, uint32_t, DirectKeyboard_Close, (uint32_t self)) {
    uint32_t arg = self ? self + 0x208 : 0;
    CALL(WindowHandlers_RemoveForCurrentThread, arg);
    uint32_t *obj = (uint32_t *)FIELD(uint32_t, self, 0x20c);
    if (obj) {
        CALL_STD(((uint32_t *)*obj)[0x20 / 4], obj);
        obj = (uint32_t *)FIELD(uint32_t, self, 0x20c);
        if (obj) {
            CALL_STD(((uint32_t *)*obj)[0x8 / 4], obj);
            FIELD(uint32_t, self, 0x20c) = 0;
        }
    }
    return 0;
}
