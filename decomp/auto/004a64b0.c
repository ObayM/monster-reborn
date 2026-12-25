#include "../types/direct_input.h"

/* Create a DirectInput object via COM, falling back to dinput.dll's DirectInputCreateA */
GAME_FN(0x4a64b0, THISCALL, uint32_t, DirectInput_CreateVersion, (DirectInput *self, uint32_t *ppOut, uint32_t arg)) {
    uint32_t instance = WinApp_Instance;
    if (self->com_ready == 0) {
        return 1;
    }
    if (WIN32(CoCreateInstance, ADDR(Com_ClsidDirectInput8), 0, 1, ADDR(Com_IidDirectInput), ppOut) == 0) {
        uint32_t *obj = (uint32_t *)*ppOut;
        if (obj == NULL) {
            return 2;
        }
        if (CALL_STD(((uint32_t *)*obj)[7], obj, instance, arg) != 0) {  /* IDirectInputA::Initialize */
            return 3;
        }
    } else {
        uint32_t create;
        if (DirectInput_Dll == 0) {
            DirectInput_Dll = WIN32(LoadLibraryA, STR(0x5eca20, "dinput.dll"));
            if (DirectInput_Dll == 0) {
                return 4;
            }
        }
        create = WIN32(GetProcAddress, DirectInput_Dll, ADDR(DirectInput_CreateProcName));
        if (create == 0) {
            return 5;
        }
        if (CALL_STD(create, instance, arg, ppOut, 0) != 0) {
            return 6;
        }
    }
    return 0;
}
