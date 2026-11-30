#include "../decomp.h"

/* Create a DirectInput object via COM, falling back to dinput.dll's DirectInputCreateA */
GAME_FN(0x4a64b0, THISCALL, uint32_t, DInput_Create_4a64b0, (void *self, uint32_t *ppOut, uint32_t arg)) {
    uint32_t inst = GAME_VAR(uint32_t, 0x5f3484);
    if (FIELD(uint8_t, self, 0xc) == 0) {
        return 1;
    }
    if (CALL_STD(GAME_VAR(uint32_t, 0x5da338), 0x5ddc10, 0, 1, 0x5ddc00, ppOut) == 0) {
        uint32_t *obj = (uint32_t *)*ppOut;
        if (obj == NULL) {
            return 2;
        }
        if (CALL_THIS(((uint32_t *)*obj)[7], obj, inst, arg) != 0) {
            return 3;
        }
    } else {
        uint32_t fn;
        if (GAME_VAR(uint32_t, 0x5f6d54) == 0) {
            GAME_VAR(uint32_t, 0x5f6d54) = CALL_STD(GAME_VAR(uint32_t, 0x5da1d0), 0x5eca20);
            if (GAME_VAR(uint32_t, 0x5f6d54) == 0) {
                return 4;
            }
        }
        fn = CALL_STD(GAME_VAR(uint32_t, 0x5da1c8), GAME_VAR(uint32_t, 0x5f6d54), 0x5eca0c);
        if (fn == 0) {
            return 5;
        }
        if (CALL_STD(fn, inst, arg, ppOut, 0) != 0) {
            return 6;
        }
    }
    return 0;
}
