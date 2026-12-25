/* Button state, joystick, device list */
#include "../types/direct_input.h"

/* constructor: sets the device vtable and clears current and both halves of down */
GAME_FN(0x547780, THISCALL, Buttons *, PadDevice_Construct, (Buttons *self)) {
    uint32_t *down = (uint32_t *)self->down;
    self->vtbl = ADDR(PadDevice_Vtable);
    self->current = 0;
    for (int i = 0; i < 0x80; i++) {
        down[i] = 0;
    }
    return self;
}

GAME_DELETE(0x5477a0, PadDevice_Delete, PadDevice_Destruct)

/* puts the device vtable back, as destructors do */
GAME_FN(0x5477c0, THISCALL, void, PadDevice_Destruct, (Buttons *self)) {
    self->vtbl = ADDR(PadDevice_Vtable);
}

/* Down now and not on the update before. */
GAME_FN(0x5477d0, THISCALL, uint32_t, Buttons_IsPressed, (Buttons *buttons, uint32_t button)) {
    uint8_t *down = buttons->down[0];
    uint32_t now = buttons->current << 8;   /* this update's half of down, as a byte offset */
    if (down[now + button] == 0) {
        return now;
    }
    return now | (down[0x100 + button - now] == 0);
}

/* the half of down this update reads and writes, as a byte pointer */
GAME_FN(0x547800, THISCALL, uint32_t, Buttons_GetCurrent, (Buttons *buttons)) {
    return (uint32_t)(uintptr_t)buttons->down[buttons->current];
}

/* constructor: calls base ctor, sets vtable and default fields */
GAME_FN(0x547810, THISCALL, uint32_t, Pad_Construct, (Pad *self)) {
    CALL(Buttons_Construct, &self->buttons);
    self->owns = 0;
    self->impl = NULL;
    self->buttons.vtbl = ADDR(Pad_Vtable);
    self->button_count = 2;
    self->device = 2;
    return (uint32_t)self;
}

/* the pad's button count */
GAME_FN(0x547850, THISCALL, uint32_t, Pad_GetButtonCount, (Pad *self)) {
    return self->button_count;
}

GAME_DELETE(0x547860, Pad_Delete, Pad_Destruct)

/* destructor: resets the vtable, drops the device, releases an owned impl, then the base destructor */
GAME_FN(0x547880, THISCALL, uint32_t, Pad_Destruct, (Pad *self)) {
    FIELD(uint32_t, self, 0) = ADDR(Pad_Vtable);
    CALL(Pad_DropDevice, self);
    if (self->owns) {
        void *impl = self->impl;
        if (impl != NULL)
            VCALL(impl, PAD_DEVICE_DELETE, 1);
    }
    return CALL(Buttons_Destruct, self);
}

/* forwards to the impl's clear method, if there is an impl */
GAME_FN(0x5478f0, THISCALL, void, Pad_Clear, (Pad *self)) {
    if (self->impl != NULL)
        VCALL(self->impl, PAD_CLEAR);
}

/* keeps the count and passes it on to the impl, if there is one */
GAME_FN(0x547900, THISCALL, uint32_t, Pad_SetButtonCount, (Pad *self, uint32_t value)) {
    self->button_count = value;
    if (self->impl == NULL)
        return 0;
    return VCALL(self->impl, PAD_SET_BUTTON_COUNT, value);
}

/* selects a device and drops whatever impl the pad had */
GAME_FN(0x547930, THISCALL, uint32_t, Pad_SetDevice, (Pad *self, uint32_t value)) {
    self->device = value;
    CALL(Pad_DropDevice, self);
    return 0;
}

/* makes sure an impl exists, creating it if needed, then polls it */
GAME_FN(0x547950, THISCALL, uint32_t, Pad_Poll, (Pad *self)) {
    if (self->impl == NULL && CALL(Pad_CreateDevice, self) != 0)
        return 0xffffffff;
    return VCALL(self->impl, PAD_POLL);
}

/* asks the impl whether a button is down, false when there is none */
GAME_FN(0x547980, THISCALL, uint8_t, Pad_IsDown, (Pad *self, uint32_t button)) {
    if (self->impl == NULL)
        return 0;
    return (uint8_t)VCALL(self->impl, PAD_IS_DOWN, button);
}

/* asks the impl whether a button was pressed since the last poll, false when there is none */
GAME_FN(0x5479a0, THISCALL, uint32_t, Pad_IsPressed, (Pad *self, uint32_t button)) {
    if (self->impl == NULL)
        return 0;
    return VCALL(self->impl, PAD_IS_PRESSED, button);
}

/* returns the impl's button snapshot, 0 when there is none */
GAME_FN(0x5479c0, THISCALL, uint32_t, Pad_GetButtons, (Pad *self)) {
    if (self->impl == NULL)
        return 0;
    return VCALL(self->impl, PAD_GET_BUTTONS);
}

/* forgets the impl, deleting it first if the pad owned it */
GAME_FN(0x5479e0, THISCALL, uint32_t, Pad_DropDevice, (Pad *self)) {
    uint8_t owned = self->owns;
    self->owns = 0;
    if (owned == 0) {
        self->impl = NULL;
        return 0;
    }
    void *impl = self->impl;
    self->impl = NULL;
    if (impl != NULL)
        VCALL(impl, PAD_DEVICE_DELETE, 1);
    return 0;
}

/* Devices 0 to 2 are winmm joysticks, 3 to 18 DirectInput, 19 none. */
GAME_FN(0x547a20, THISCALL, int32_t, Pad_CreateDevice, (Pad *self)) {
    int32_t type = (int32_t)self->device;

    if (type == PAD_DEVICE_NONE) {
        return 2;
    }

    uint32_t obj;
    if (type >= 0 && type <= 2) {
        uint32_t mem = CALL(Mem_Alloc, 0x228);
        obj = mem ? CALL(Joystick_Construct, mem, self->device, self->button_count) : 0;
    } else if (type >= 3 && type <= 0x12) {
        uint32_t mem = CALL(Mem_Alloc, 0x4a4);
        obj = mem ? CALL(DirectPad_Construct, mem, self->device, self->button_count) : 0;
    } else {
        return 1;
    }

    uint8_t owns = self->owns;
    self->owns = 0;
    if (owns != 0) {
        Buttons *old = self->impl;
        self->impl = NULL;
        if (old != NULL) {
            VCALL(old, PAD_DEVICE_DELETE, 1);
        }
    } else {
        self->impl = NULL;
    }
    if (obj != 0) {
        self->impl = (Buttons *)obj;
        self->owns = 1;
    }
    uint32_t ready = VCALL(self->impl, PAD_IS_READY);
    return (ready & 0xff) ? 0 : 2;
}

GAME_FN(0x547bb0, THISCALL, uint32_t, Joystick_GetButtonCount, (Joystick *self)) {
    return self->button_count;
}

GAME_FN(0x547bc0, THISCALL, uint8_t, Joystick_IsReady, (Joystick *self)) {
    return self->ready;
}

GAME_DELETE(0x547bd0, Joystick_Delete, Joystick_Destruct)

/* constructor: base init, sets vtable and two fields, then calls an init helper */
GAME_FN(0x547bf0, THISCALL, void *, Joystick_Construct, (Joystick *self, uint32_t device, uint32_t button_count)) {
    CALL(PadDevice_Construct, self);
    self->device = device;
    self->buttons.vtbl = ADDR(Joystick_Vtable);
    self->button_count = button_count;
    CALL(Joystick_Init, self);
    return self;
}

/* destructor: set vtable, call helper, then base destructor-style call */
GAME_FN(0x547c50, THISCALL, uint32_t, Joystick_Destruct, (Joystick *self)) {
    self->buttons.vtbl = ADDR(Joystick_Vtable);
    CALL(Duel_CanViewAll);
    return CALL(PadDevice_Destruct, self);
}

/* stores the new button count and clears the button state */
GAME_FN(0x547CA0, THISCALL, uint32_t, Joystick_SetButtonCount, (Joystick *self, uint32_t value)) {
    self->button_count = value;
    VCALL(self, PAD_CLEAR);
    return 0;
}

/* stores the device number, then reinitializes the pad */
GAME_FN(0x547cc0, THISCALL, uint32_t, Joystick_SetDevice, (Joystick *self, uint32_t device)) {
    self->device = device;
    CALL(Duel_CanViewAll);
    return CALL(Joystick_Init, self);
}

GAME_FN(0x547ce0, CDECLCALL, uint32_t, Duel_CanViewAll, (void)) {
    return 0;
}

/* Joystick init: probes device caps/position, stores axis thresholds, clears state block */
GAME_FN(0x547cf0, THISCALL, uint32_t, Joystick_Init, (Joystick *self)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t *caps = (uint32_t *)(frame + 0x1c);
    uint32_t result;
    uint32_t xmin, xmax, ymin, ymax;

    self->ready = 0;
    if (self->device == PAD_DEVICE_NONE) {
        return 2;
    }
    if (WIN32(joyGetNumDevs) == 0) {
        return 1;
    }

    switch (self->device) {
    case 0:
        result = WIN32(joyGetDevCapsA, 0,
                       (uint32_t)(frame + 0x1c), 0x194);
        if (result != 0) goto fail;
        self->joy_id = 0;
        break;
    case 1:
        result = WIN32(joyGetDevCapsA, 1,
                       (uint32_t)(frame + 0x1c), 0x194);
        if (result != 0) goto fail;
        self->joy_id = 1;
        break;
    case 2:
        result = WIN32(joyGetDevCapsA, 0,
                       (uint32_t)(frame + 0x1c), 0x194);
        if (result == 0) {
            self->joy_id = 0;
        } else {
            result = WIN32(joyGetDevCapsA, 1,
                           (uint32_t)(frame + 0x1c), 0x194);
            if (result != 0) goto fail;
            self->joy_id = 1;
        }
        break;
    default:
        goto fail;
    }

    xmin = caps[9];
    xmax = caps[10];
    ymin = caps[11];
    ymax = caps[12];

    self->left_below = (xmax + xmin * 2) / 3;
    self->right_above = (xmin + xmax * 2) / 3;
    self->up_below = (ymax + ymin * 2) / 3;
    self->down_above = (ymin + ymax * 2) / 3;

    result = WIN32(joyGetPos, self->joy_id,
                   (uint32_t)(frame + 0xc));
    if (result != 0) {
        return 2;
    }

    self->ready = 1;
    for (uint32_t i = 0; i < 0x80; i++) {
        FIELD(uint32_t, self, 8 + i * 4) = 0;
    }
    return 0;

fail:
    self->device = PAD_DEVICE_NONE;
    return 2;
}

typedef struct JoyPollInfo {
    uint32_t wXpos;    /* 0x00 */
    uint32_t wYpos;    /* 0x04 */
    uint32_t wZpos;    /* 0x08 */
    uint32_t wButtons; /* 0x0c */
} JoyPollInfo;
_Static_assert(offsetof(JoyPollInfo, wYpos) == 4 && offsetof(JoyPollInfo, wXpos) == 0 &&
               offsetof(JoyPollInfo, wButtons) == 0x0c && sizeof(JoyPollInfo) == 0x10,
               "JoyPollInfo");

typedef struct JoyPollInfoEx {
    uint32_t dwSize;         /* 0x00 */
    uint32_t dwFlags;        /* 0x04 */
    uint32_t dwXpos;         /* 0x08 */
    uint32_t dwYpos;         /* 0x0c */
    uint32_t dwZpos;         /* 0x10 */
    uint32_t dwRpos;         /* 0x14 */
    uint32_t dwUpos;         /* 0x18 */
    uint32_t dwVpos;         /* 0x1c */
    uint32_t dwButtons;      /* 0x20 */
    uint32_t dwButtonNumber; /* 0x24 */
    uint32_t dwPOV;          /* 0x28 */
    uint32_t dwReserved1;    /* 0x2c */
    uint32_t dwReserved2;    /* 0x30 */
} JoyPollInfoEx;
_Static_assert(offsetof(JoyPollInfoEx, dwSize) == 0 &&
               offsetof(JoyPollInfoEx, dwFlags) == 4 &&
               offsetof(JoyPollInfoEx, dwXpos) == 8 &&
               offsetof(JoyPollInfoEx, dwYpos) == 0x0c &&
               offsetof(JoyPollInfoEx, dwButtons) == 0x20 &&
               sizeof(JoyPollInfoEx) == 0x34,
               "JoyPollInfoEx");

/* Polls the configured joystick and records its directional/button state into the active input slot */
GAME_FN(0x547e60, THISCALL, uint32_t, Joystick_Poll, (Joystick *self)) {
    if (self->ready == 0) {
        return 1;
    }

    self->buttons.current = 1u - self->buttons.current;

    Buttons *buttons = &self->buttons;
    uint32_t x, y, button_bits;

    if ((int32_t)self->button_count <= 4) {
        JoyPollInfo info = {0};

        if (WIN32(joyGetPos, self->joy_id, &info) != 0) {
            return 2;
        }

        y = info.wYpos & 0xffffu;
        x = info.wXpos & 0xffffu;
        button_bits = info.wButtons & 0xffffu;
    } else {
        JoyPollInfoEx info_ex = {0};
        info_ex.dwSize = 0x34;
        info_ex.dwFlags = 0xff;

        if (WIN32(joyGetPosEx, self->joy_id, &info_ex) != 0) {
            return 2;
        }

        y = info_ex.dwYpos & 0xffffu;
        x = info_ex.dwXpos & 0xffffu;
        button_bits = info_ex.dwButtons;
    }

    buttons->down[buttons->current][0] = (uint8_t)(y < self->up_below);
    buttons->down[buttons->current][1] = (uint8_t)(y > self->down_above);
    buttons->down[buttons->current][2] = (uint8_t)(x < self->left_below);
    buttons->down[buttons->current][3] = (uint8_t)(x > self->right_above);

    for (int32_t i = 0; i < (int32_t)self->button_count; i++) {
        buttons->down[buttons->current][4 + i] = (uint8_t)(button_bits & 1u);
        button_bits >>= 1;
    }

    return 0;
}

/* if enabled and attached, releases the owned object through its vtable slot 0x24 */
GAME_FN(0x548030, THISCALL, void, PadDeviceRef_Destruct, (uint8_t *self)) {
    if (self[0] != 0) {
        void *obj = *(void **)(self + 4);
        if (obj != NULL) {
            VCALL(obj, PAD_DEVICE_DELETE, 1);
        }
    }
}

GAME_EMPTY_INIT(0x548050, Pad_StaticInit1)

/* constructs the global device list, then registers its cleanup */
GAME_FN(0x548080, THISCALL, uint32_t, DeviceVector_StaticInit, (void *self)) {
    CALL(DeviceVector_ConstructGlobal, self);
    return CALL(DeviceVector_AtExit);
}

/* empties the global device list; the odd byte keeps MSVC's guard structure happy */
GAME_FN(0x548090, THISCALL, void, DeviceVector_ConstructGlobal, (void *self)) {
    Pad_DeviceVector = (uint8_t)((uintptr_t)self >> 24);
    Pad_Devices = 0;
    Pad_DevicesEnd = 0;
    Pad_VectorSize = 0;
}

/* registers the cleanup of the global device list */
GAME_FN(0x5480b0, CDECLCALL, uint32_t, DeviceVector_AtExit, (void)) {
    return CALL(Exit_Register, AT_DeviceVector_StaticDestruct);
}

/* frees the device list once, guarded by bit 0 of the shared init flag */
GAME_FN(0x5480c0, CDECLCALL, void, DeviceVector_StaticDestruct, (void)) {
    uint8_t flags = Pad_StaticInitFlags;
    if ((flags & 1) == 0) {
        Pad_StaticInitFlags = (uint8_t)(flags | 1);
        CALL(Mem_Free, Pad_Devices);
        Pad_Devices = 0;
        Pad_DevicesEnd = 0;
        Pad_VectorSize = 0;
    }
}

/* constructs the owned pad list, then registers its cleanup */
GAME_FN(0x548100, CDECLCALL, uint32_t, PadListRef_StaticInit, (void)) {
    CALL(PadListRef_ConstructGlobal);
    return CALL(PadListRef_AtExit);
}

/* the global pad list starts out empty and unowned */
GAME_FN(0x548110, CDECLCALL, void, PadListRef_ConstructGlobal, (void)) {
    Pad_ListOwned = 0;
    Pad_List = 0;
}

/* registers the cleanup of the owned pad list */
GAME_FN(0x548120, CDECLCALL, uint32_t, PadListRef_AtExit, (void)) {
    return CALL(Exit_Register, AT_PadListRef_StaticDestruct);
}

/* releases the owned pad list once, guarded by bit 1 of the shared init flag */
GAME_FN(0x548130, CDECLCALL, void, PadListRef_StaticDestruct, (void)) {
    uint8_t flags = Pad_StaticInitFlags;
    if ((flags & 2) == 0) {
        Pad_StaticInitFlags = (uint8_t)(flags | 2);
        if (Pad_ListOwned != 0) {
            uint32_t obj = Pad_List;
            if (obj != 0) {
                uint32_t vtbl = *(uint32_t *)obj;
                CALL_THIS(*(uint32_t *)vtbl, obj, 1);
            }
        }
    }
}

/* one entry of Pad_Devices */
typedef struct PadListEntry {
    uint32_t guid[4];       /* 0x00  the device GUID */
    uint8_t ready;          /* 0x10 */
} PadListEntry;

/* DirectInput enumeration callback: keeps the device GUID. */
GAME_FN(0x548160, STDCALL, uint32_t, PadList_AddDevice, (void *src, uint32_t unused))
{
    uint32_t count = Pad_DeviceCount;

    if ((int32_t)count >= 0x10)
        return 0;

    uint32_t *guid = (uint32_t *)src + 1;
    PadListEntry *entry = (PadListEntry *)(Pad_Devices + count * 0x14u);

    entry->guid[0] = guid[0];
    entry->guid[1] = guid[1];
    entry->guid[2] = guid[2];
    entry->guid[3] = guid[3];

    count = Pad_DeviceCount;
    *(uint8_t *)(Pad_Devices + count * 0x14u + 0x10) = 1;

    count = Pad_DeviceCount;
    Pad_DeviceCount = count + 1u;

    (void)unused;
    return 1;
}

/* constructor: installs the vtable, grows the shared 20-byte-element device vector to 16,
   clears the new slots, and registers with DirectInput, enumerating its devices */
GAME_FN(0x5481c0, THISCALL, uint32_t, PadList_Construct, (uint32_t *self))
{
    uint8_t blank[0x14] = { 0 };   /* never set in the original */
    uint32_t old_end, old_first, new_first, insert_at;
    int need_insert;

    self[0] = ADDR(PadList_Vtable);

    old_end = Pad_DevicesEnd;
    old_first = Pad_Devices;
    /* original has a rep-movsd element shift loop here whose source equals its limit (never runs) */
    CALL_FAST(AT_Vector8_DestroyNothing, ADDR(Pad_DeviceVector), old_end, old_first, old_end);

    new_first = Pad_Devices;
    Pad_DevicesEnd = old_first;

    need_insert = 1;
    insert_at = 0;
    if (new_first != 0) {
        insert_at = (uint32_t)((int32_t)(old_first - new_first) / 20);
        if (insert_at >= 16) {
            need_insert = 0;
            if (CALL_FAST(AT_DeviceVector_Count, ADDR(Pad_DeviceVector), insert_at) > 16) {
                uint32_t erase_first = Pad_Devices + 0x140;
                CALL_FAST(AT_DeviceVector_Erase, ADDR(Pad_DeviceVector), erase_first, erase_first, Pad_DevicesEnd);
            }
        }
    }

    if (need_insert) {
        CALL_FAST(AT_DeviceVector_Insert, ADDR(Pad_DeviceVector), insert_at, old_first, 16 - insert_at, (uint32_t)(uintptr_t)blank);
    }

    {
        uint32_t element = Pad_Devices;
        uint32_t end = Pad_DevicesEnd;
        while (element != end) {
            *(uint8_t *)(element + 0x10) = 0;
            element += 0x14;
            end = Pad_DevicesEnd;
        }
    }

    FIELD(uint8_t, self, 4) = 0;

    {
        uint32_t users = DirectInput_Users;
        Pad_DeviceCount = 0;
        DirectInput_Users = users + 1;
        if (users == 0) {
            CALL(DirectInput_Recreate, ADDR(DirectInput_Owned));
        }
    }

    {
        struct DirectInput *input = (struct DirectInput *)(uintptr_t)DirectInput_Object;
        uint32_t com = input->version5;
        if (com != 0) {
            /* IDirectInput::EnumDevices(4 = game controllers, callback, this, flags) */
            CALL_STD(FIELD(uint32_t, FIELD(uint32_t, com, 0), 0x10), com, 4, AT_PadList_AddDevice, (uint32_t)self, 1);
            FIELD(uint8_t, self, 4) = 1;
        }
    }

    return (uint32_t)self;
}

GAME_DELETE(0x5482f0, PadList_Delete, PadList_Destruct)

/* resets the object's vtable and tears down the shared DirectInput object when its last user lets go */
GAME_FN(0x548310, THISCALL, void, PadList_Destruct, (void *self))
{
    uint32_t users, com;
    uint8_t owned;

    *(uint32_t *)self = ADDR(PadList_Vtable);

    users = DirectInput_Users - 1;
    DirectInput_Users = users;
    if (users != 0) {
        return;
    }

    owned = DirectInput_Owned;
    DirectInput_Owned = 0;
    if (owned == 0) {
        DirectInput_Object = 0;
        return;
    }

    com = DirectInput_Object;
    DirectInput_Object = 0;
    if (com != 0) {
        CALL_THIS(*(uint32_t *)(*(uint32_t *)com), (void *)com, 1);
    }
}

GAME_FN(0x548350, THISCALL, uint32_t, DirectPad_GetButtonCount, (struct DirectPad *pad))
{
    return pad->button_count;
}

GAME_FN(0x548360, THISCALL, uint8_t, DirectPad_IsReady, (struct DirectPad *pad))
{
    return pad->ready;
}

GAME_DELETE(0x548370, DirectPad_Delete, DirectPad_Destruct)
GAME_EMPTY_INIT(0x548f10, Pad_StaticInit2)
GAME_EMPTY_INIT(0x548f40, Pad_StaticInit3)

/* Constructor: sets the vtable and clears the current half and both button buffers. */
GAME_FN(0x548f70, THISCALL, Buttons *, Buttons_Construct, (Buttons *self)) {
    uint32_t *word = (uint32_t *)self->down;

    self->vtbl = ADDR(Buttons_Vtable);
    self->current = 0;
    for (uint32_t i = 0; i < 128; i++) {
        word[i] = 0;
    }
    return self;
}

GAME_DELETE(0x548f90, Buttons_Delete, Buttons_Destruct)

/* Restores the base vtable. */
GAME_FN(0x548fb0, THISCALL, void, Buttons_Destruct, (Buttons *self)) {
    self->vtbl = ADDR(Buttons_Vtable);
}

/* Returns the button state with the index's upper 24 bits passed through in the result. */
GAME_FN(0x548fc0, THISCALL, uint32_t, Buttons_IsDown, (Buttons *self, uint32_t index)) {
    uint32_t offset = (self->current << 8) + index;
    uint32_t down = self->down[self->current][index] != 0;
    return (offset & 0xffffff00u) | down;
}

GAME_EMPTY_INIT(0x548fe0, Pad_StaticInit4)
