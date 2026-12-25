#include "../decomp.h"

/* destructor: resets vtable pointers, calls a cleanup, releases a global refcounted singleton, then base dtor */
GAME_FN(0x4a6680, THISCALL, uint32_t, sub_4a6680, (void *self)) {
    FIELD(uint32_t, self, 0) = STR(0x5dc6ac, "`fJ");
    FIELD(uint32_t, self, 0x208) = STR(0x5dc6a8, " iJ");
    CALL(InputDevice_Release, self);
    GAME_VAR(int32_t, 0x5f6d50) = GAME_VAR(int32_t, 0x5f6d50) - 1;
    if (GAME_VAR(int32_t, 0x5f6d50) == 0) {
        uint8_t flag = GAME_VAR(uint8_t, 0x5f6d48);
        GAME_VAR(uint8_t, 0x5f6d48) = 0;
        if (flag != 0) {
            void **obj = GAME_VAR(void **, 0x5f6d4c);
            GAME_VAR(void **, 0x5f6d4c) = NULL;
            if (obj != NULL) {
                CALL_THIS(((uint32_t *)*obj)[0], obj, 1);
            }
        } else {
            GAME_VAR(void **, 0x5f6d4c) = NULL;
        }
    }
    return CALL(InitVtable_548fb0, self);
}
