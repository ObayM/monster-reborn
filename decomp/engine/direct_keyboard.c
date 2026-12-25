/* DirectInput keyboard */
#include "../types/direct_input.h"

/* Constructor: registers the message vtable and shares the global DirectInput singleton, creating it for the first user */
GAME_FN(0x4a6580, THISCALL, void *, DirectKeyboard_Construct, (DirectKeyboard *self)) {
    CALL(Buttons_Construct, self);
    self->keys.vtbl = ADDR(MessageHandler_Vtable);
    self->message_vtbl = ADDR(DirectKeyboard_MessageVtable);
    self->keys.vtbl = ADDR(DirectKeyboard_Vtable);

    if (DirectInput_Users++ == 0) {
        uint8_t owned = DirectInput_Owned;
        uint32_t old = DirectInput_Object;
        DirectInput_Owned = 0;
        DirectInput_Object = 0;
        if (owned && old) VCALL(old, 0, 1);
        uint32_t mem = CALL(Mem_Alloc, 0x10);
        DirectInput_Object = mem ? CALL(DirectInput_Construct, mem) : 0;
        DirectInput_Owned = 1;
    }
    self->device = 0;
    CALL(DirectKeyboard_Open, self);
    return self;
}

GAME_DELETE(0x4a6660, DirectKeyboard_Delete, DirectKeyboard_Destruct)

/* Destructor: restores the vtables, closes the device and lets go of the shared DirectInput singleton */
GAME_FN(0x4a6680, THISCALL, uint32_t, DirectKeyboard_Destruct, (DirectKeyboard *self)) {
    self->keys.vtbl = ADDR(DirectKeyboard_Vtable);
    self->message_vtbl = ADDR(DirectKeyboard_MessageVtable);
    CALL(DirectKeyboard_Close, self);
    if (--DirectInput_Users == 0) {
        uint8_t owned = DirectInput_Owned;
        DirectInput_Owned = 0;
        if (owned) {
            void **obj = GAME_VAR(void **, ADDR(DirectInput_Object));
            DirectInput_Object = 0;
            if (obj != NULL) {
                CALL_THIS(((uint32_t *)*obj)[0], obj, 1);
            }
        } else {
            DirectInput_Object = 0;
        }
    }
    return CALL(Buttons_Destruct, self);
}

/* Creates the keyboard device through the global DirectInput, sets data format and cooperative level, and acquires it.
 * Returns 0 on success, or 7, 8 or 9 for the failing step. */
GAME_FN(0x4a6720, THISCALL, uint32_t, DirectKeyboard_Open, (DirectKeyboard *self)) {
    CALL(DirectKeyboard_Close, self);
    self->keys.current = 0;
    uint32_t *down = (uint32_t *)self->keys.down;
    for (uint32_t i = 0; i < 0x80; i++) down[i] = 0;

    uint32_t *device_slot = &self->device;
    DirectInput *input = (DirectInput *)(uintptr_t)DirectInput_Object;
    uint32_t *com = (uint32_t *)input->version3;
    if (CALL_STD(((uint32_t *)*com)[3], com, ADDR(Input_GuidSysKeyboard), device_slot, 0) != 0) return 7;

    uint32_t *device = (uint32_t *)*device_slot;
    if (CALL_STD(((uint32_t *)*device)[0x2c / 4], device, ADDR(Data_DIKbDataFormat)) != 0) {
        device = (uint32_t *)*device_slot;
        if (device) {
            CALL_STD(((uint32_t *)*device)[2], device);
            *device_slot = 0;
        }
        return 8;
    }

    uint32_t set_coop = ((uint32_t *)*(uint32_t *)*device_slot)[0x34 / 4];
    uint32_t window = CALL_STD(AT_WinApp_GetCurrentWindow, 6);
    if (CALL_STD(set_coop, *device_slot, window) != 0) {
        device = (uint32_t *)*device_slot;
        if (device) {
            CALL_STD(((uint32_t *)*device)[2], device);
            *device_slot = 0;
        }
        return 9;
    }

    self->acquired = 0;
    CALL(WindowHandlers_AddForCurrentThread, self ? (uint32_t)&self->message_vtbl : 0);
    if (self->acquired == 0) {
        device = (uint32_t *)self->device;
        if (CALL_STD(((uint32_t *)*device)[0x1c / 4], device) != 0) {
            self->acquired = 0;
            return 0;
        }
    }
    self->acquired = 1;
    return 0;
}

/* Unregisters the message handler, then unacquires and releases the device */
GAME_FN(0x4a6810, THISCALL, uint32_t, DirectKeyboard_Close, (DirectKeyboard *self)) {
    CALL(WindowHandlers_RemoveForCurrentThread, self ? (uint32_t)&self->message_vtbl : 0);
    uint32_t *device = (uint32_t *)self->device;
    if (device) {
        CALL_STD(((uint32_t *)*device)[0x20 / 4], device);
        device = (uint32_t *)self->device;
        if (device) {
            CALL_STD(((uint32_t *)*device)[0x8 / 4], device);
            self->device = 0;
        }
    }
    return 0;
}

/* polls the keyboard device (vtbl 0x1c = Acquire, 0x24 = GetDeviceData) into the current half of the
 * double key state; a lost read (0x8007001e) is answered by reacquiring, any other failure clears
 * that half and reports failure, only a successful read returns 0 */
/* zeroes the current half of the double key state */
static void Clear_Current_Keys(DirectKeyboard *self)
{
    uint32_t *page = (uint32_t *)self->keys.down[self->keys.current];
    for (uint32_t i = 0x40; i != 0; i--)
        *page++ = 0;
}

GAME_FN(0x4a6860, THISCALL, uint32_t, DirectKeyboard_Poll, (DirectKeyboard *self)) {
    if (self->device == 0)
        return 1;
    self->keys.current = 1 - self->keys.current;
    for (;;) {
        uint32_t *device = (uint32_t *)self->device;
        if (self->acquired == 0) {
            if (CALL_STD(((uint32_t *)*device)[0x1c / 4], device) != 0)
                break;
            self->acquired = 1;
            continue;
        }
        uint8_t *state = self->keys.down[self->keys.current];
        uint32_t result = CALL_STD(((uint32_t *)*device)[0x24 / 4], device, 0x100, state);
        if (result != 0x8007001e) {
            if (result == 0)
                return 0;
            Clear_Current_Keys(self);
            self->acquired = 0;
            return 1;
        }
        device = (uint32_t *)self->device;   /* the read may have let go of the device */
        if (CALL_STD(((uint32_t *)*device)[0x1c / 4], device) != 0)
            break;
    }
    self->acquired = 0;
    Clear_Current_Keys(self);
    return 1;
}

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

/* top bit of the key's byte in the current half of the key state */
GAME_FN(0x4a6960, THISCALL, uint32_t, DirectKeyboard_IsDown, (DirectKeyboard *self, uint32_t key)) {
    return self->keys.down[self->keys.current][key] >> 7;
}

/* Down now and not in the update before. */
GAME_FN(0x4a6980, THISCALL, uint32_t, DirectKeyboard_IsPressed, (DirectKeyboard *self, uint32_t key)) {
    uint32_t page = self->keys.current << 8;
    uint8_t *keys = self->keys.down[0];   /* both halves in one run: the current one starts at page */
    if ((keys[page + key] & 0x80) == 0)
        return page;
    uint8_t before = keys[0x100 - page + key];
    return page | ((uint8_t)~before >> 7);
}
