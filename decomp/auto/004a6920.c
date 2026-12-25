#include "../decomp.h"

/* WM_ACTIVATEAPP with a nonzero wParam: call the device's Acquire (vtbl 0x1c) and remember whether it worked */
typedef struct DirectKeyboard_Activator DirectKeyboard_Activator;
struct DirectKeyboard_Activator {
    uint32_t field0;    /* 0x00 */
    uint32_t *device;   /* 0x04 */
    uint8_t acquired;   /* 0x08 */
};
_Static_assert(offsetof(DirectKeyboard_Activator, device) == 4, "DirectKeyboard_Activator.device");
_Static_assert(offsetof(DirectKeyboard_Activator, acquired) == 8, "DirectKeyboard_Activator.acquired");

GAME_FN(0x4a6920, THISCALL, uint32_t, DirectKeyboard_OnMessage, (DirectKeyboard_Activator *self, uint32_t hwnd, uint32_t message, uint32_t activating, uint32_t lparam)) {
    if (message == 0x1c && activating != 0 && self->acquired == 0) {
        uint32_t *device = self->device;
        uint32_t result = CALL_STD(*(uint32_t *)(*device + 0x1c), device);
        self->acquired = (result == 0);
    }
    return 0;
}
