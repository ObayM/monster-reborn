#include "../decomp.h"

/* Create a DirectInput object via COM, falling back to dinput.dll's DirectInputCreateA */
GAME_FN(0x4a64b0, THISCALL, uint32_t, DirectInput_CreateVersion, (void *self, uint32_t *ppOut, uint32_t arg)) {
    uint32_t inst = WinApp_Instance;
    if (FIELD(uint8_t, self, 0xc) == 0) {
        return 1;
    }
    if (WIN32(CoCreateInstance, 0x5ddc10, 0, 1, 0x5ddc00, ppOut) == 0) {
        uint32_t *obj = (uint32_t *)*ppOut;
        if (obj == NULL) {
            return 2;
        }
        if (CALL_STD(((uint32_t *)*obj)[7], obj, inst, arg) != 0) {
            return 3;
        }
    } else {
        uint32_t fn;
        if (DirectInput_Dll == 0) {
            DirectInput_Dll = WIN32(LoadLibraryA, STR(0x5eca20, "dinput.dll"));
            if (DirectInput_Dll == 0) {
                return 4;
            }
        }
        fn = WIN32(GetProcAddress, DirectInput_Dll, 0x5eca0c);
        if (fn == 0) {
            return 5;
        }
        if (CALL_STD(fn, inst, arg, ppOut, 0) != 0) {
            return 6;
        }
    }
    return 0;
}
