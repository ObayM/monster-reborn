/* DirectInput pad */
#include "../types/pad.h"

/* lets go of a lazily created singleton: clears the pointer, destroying the old object if we owned it */
static void Singleton_Drop(uint32_t *object, uint8_t *owned)
{
    uint8_t was = *owned;
    *owned = 0;
    if (was == 0) {
        *object = 0;
    } else {
        uint32_t *old = (uint32_t *)*object;
        *object = 0;
        if (old != 0) {
            VCALL(old, 0, 1);
        }
    }
}

/* constructor: sets the vtables and fields, shares the DirectInput and pad list singletons, then opens the device */
GAME_FN(0x548390, THISCALL, DirectPad *, DirectPad_Construct, (DirectPad *self, uint32_t device, uint32_t button_count)) {
    CALL(PadDevice_Construct, self);

    self->message_vtbl = ADDR(MessageHandler_Vtable);
    self->buttons.vtbl = ADDR(DirectPad_Vtable);
    self->message_vtbl = ADDR(DirectPad_MessageVtable);
    self->device = device;
    self->button_count = button_count;
    self->ready = 0;
    self->has_state = 0;
    self->input = 0;

    uint32_t users = DirectInput_Users;
    DirectInput_Users = users + 1;
    if (users == 0) {
        Singleton_Drop(&DirectInput_Object, &DirectInput_Owned);
        uint32_t object = CALL(Mem_Alloc, 0x10);
        if (object != 0) {
            object = CALL(DirectInput_Construct, (void *)object);
        }
        DirectInput_Object = object;
        DirectInput_Owned = 1;
    }

    users = Pad_ListUsers;
    Pad_ListUsers = users + 1;
    if (users == 0) {
        Singleton_Drop(&Pad_List, &Pad_ListOwned);
        uint32_t object = CALL(Mem_Alloc, 8);
        if (object != 0) {
            object = CALL(PadList_Construct, (void *)object);
        }
        Pad_List = object;
        Pad_ListOwned = 1;
    }

    CALL(WindowHandlers_AddForCurrentThread, self ? (uint32_t)(uintptr_t)&self->message_vtbl : 0);
    CALL(DirectPad_Open, self);
    return self;
}

/* when the last user of the pad list or of DirectInput is gone, let go of the shared object */
static void SharedObject_Release(uint32_t *users, uint8_t *owned, uint32_t *holder)
{
    --*users;
    if (*users != 0)
        return;

    uint8_t was_owned = *owned;
    *owned = 0;
    uint32_t *obj = (uint32_t *)*holder;
    *holder = 0;
    if (was_owned == 0 || obj == NULL)
        return;

    uint32_t *vtbl = (uint32_t *)*obj;
    CALL_THIS(vtbl[0], obj, 1);
}

/* destructor-like cleanup: resets vtables, releases two cached objects, and restores base vtable */
GAME_FN(0x548510, THISCALL, uint32_t, DirectPad_Destruct, (DirectPad *self)) {
    self->buttons.vtbl = ADDR(DirectPad_Vtable);
    self->message_vtbl = ADDR(DirectPad_MessageVtable);

    CALL(DirectPad_Release, self);

    uint32_t handlers = self ? (uint32_t)(uintptr_t)&self->message_vtbl : 0;
    CALL(WindowHandlers_RemoveForCurrentThread, handlers);

    SharedObject_Release(&Pad_ListUsers, &Pad_ListOwned, &Pad_List);
    SharedObject_Release(&DirectInput_Users, &DirectInput_Owned, &DirectInput_Object);

    return CALL(PadDevice_Destruct, self);
}

/* clears the whole button state */
GAME_FN(0x548600, THISCALL, uint32_t, PadDevice_Clear, (Buttons *self)) {
    uint32_t *word = (uint32_t *)self->down;
    for (uint32_t i = 0; i < sizeof(self->down) / 4; i++) {
        *word++ = 0;
    }
    return 0;
}

/* sets the pad's button count */
GAME_FN(0x548620, THISCALL, uint32_t, DirectPad_SetButtonCount, (DirectPad *self, uint32_t value)) {
    self->button_count = value;
    CALL(DirectPad_Release, self);
    return 0;
}

/* sets which device the pad uses */
GAME_FN(0x548640, THISCALL, uint32_t, DirectPad_SetDevice, (DirectPad *self, uint32_t value)) {
    self->device = value;
    CALL(DirectPad_Release, self);
    return 0;
}

/* tears down the object referenced at 0x22c: calls vtable[0x20] then vtable[8], then clears flags */
GAME_FN(0x548660, THISCALL, uint32_t, DirectPad_Release, (DirectPad *self)) {
    void *device = (void *)self->input;
    if (device != NULL) {
        uint32_t fn = *(uint32_t *)(*(uint32_t *)device + 0x20);
        CALL_STD(fn, device);
        device = (void *)self->input;
        if (device != NULL) {
            uint32_t fn = *(uint32_t *)(*(uint32_t *)device + 0x8);
            CALL_STD(fn, device);
            self->input = 0;
        }
    }
    self->ready = 0;
    self->has_state = 0;
    self->input = 0;
    return 0;
}

/* DIPROPDWORD-style parameter block handed to the device's GetProperty: the range comes back in the two out fields */
typedef struct LoadParams LoadParams;

struct LoadParams {
    uint32_t size;    /* 0x00 */
    uint32_t stride;  /* 0x04 */
    uint32_t mode;    /* 0x08 */
    uint32_t flags;   /* 0x0c */
    uint32_t out0;    /* 0x10 */
    uint32_t out1;    /* 0x14 */
};
_Static_assert(offsetof(LoadParams, size) == 0x00 &&
               offsetof(LoadParams, stride) == 0x04 &&
               offsetof(LoadParams, mode) == 0x08 &&
               offsetof(LoadParams, flags) == 0x0c &&
               offsetof(LoadParams, out0) == 0x10 &&
               offsetof(LoadParams, out1) == 0x14, "LoadParams");

static uint32_t VTableGet(uint32_t obj, uint32_t off) {
    return *(uint32_t *)(*(uint32_t *)(uintptr_t)obj + off);
}

/* opens the DirectInput device the pad is set to and reads its axis ranges */
GAME_FN(0x5486b0, THISCALL, uint32_t, DirectPad_Open, (DirectPad *pad)) {
    uint32_t device_out;
    LoadParams props;
    uint32_t i;

    CALL(DirectPad_Release, pad);
    pad->ready = 0;
    if (pad->device == PAD_DEVICE_NONE)
        return 2;

    pad->buttons.current = 0;
    for (i = 0; i < 0x80; i++)
        ((uint32_t *)pad->buttons.down)[i] = 0;

    if (Pad_DeviceCount == 0)
        return 2;

    device_out = 0;
    {
        uint32_t direct_input = *(uint32_t *)(DirectInput_Object + 8);
        uint32_t entry, result;

        if (direct_input == 0)
            return 2;

        entry = Pad_Devices + (pad->device - PAD_DEVICE_DIRECTINPUT) * 20u;
        if (FIELD(uint8_t, entry, 0x10) == 0) {
            pad->device = PAD_DEVICE_NONE;
            return 2;
        }

        result = CALL_THIS(VTableGet(direct_input, 0xc), direct_input, direct_input, entry, &device_out, 0);
        if ((int32_t)result < 0)
            return 2;
    }

    /* turn the created object into the interface we keep, then drop the original */
    {
        uint32_t created = device_out;
        uint32_t result = CALL_STD(VTableGet(created, 0), created, 0x5ddbf0, &pad->input);
        CALL_STD(VTableGet(created, 8), created);
        if ((int32_t)result < 0)
            return 2;
    }

    /* sizes first, then ask the device what it is and what it can do */
    {
        uint32_t device = pad->input;
        FIELD(uint32_t, pad->instance, 0x00) = 0x244;
        CALL_THIS(VTableGet(device, 0x3c), device, device, pad->instance);

        device = pad->input;
        FIELD(uint32_t, pad->caps, 0x00) = 0x2c;
        CALL_THIS(VTableGet(device, 0xc), device, device, pad->caps);
    }

    {
        uint32_t device = pad->input;
        if (CALL_STD(VTableGet(device, 0x2c), device, 0x5ddcb0) != 0) {
            uint32_t chk = pad->input;
            if (chk != 0) {
                CALL_STD(VTableGet(chk, 8), chk);
                pad->input = 0;
            }
            return 2;
        }
    }

    {
        uint32_t device = pad->input;
        uint32_t format_slot = VTableGet(device, 0x34);
        uint32_t window = CALL(WinApp_GetCurrentWindow, 6);
        uint32_t result = CALL_STD(format_slot, device, window, 6);
        if (result != 0) {
            uint32_t chk = pad->input;
            if (chk != 0) {
                CALL_STD(VTableGet(chk, 8), chk);
                pad->input = 0;
            }
        }
    }

    /* left/right axis range: keep the third of the range each side of centre */
    for (i = 0; i < 6; i++)
        ((uint32_t *)&props)[i] = 0;
    props.size = 0x18;
    props.stride = 0x10;
    props.mode = 0;
    props.flags = 1;
    {
        uint32_t device = pad->input;
        CALL_STD(VTableGet(device, 0x14), device, 4, &props);
    }
    {
        uint32_t low = props.out0;
        uint32_t high = props.out1;
        int32_t below = (int32_t)(high + low * 2u);
        int32_t above = (int32_t)(low + high * 2u);
        pad->left_below = (uint32_t)(below / 3);
        pad->right_above = (uint32_t)(above / 3);
    }

    /* up/down axis range the same way */
    for (i = 0; i < 6; i++)
        ((uint32_t *)&props)[i] = 0;
    props.size = 0x18;
    props.stride = 0x10;
    props.mode = 4;
    props.flags = 1;
    {
        uint32_t device = pad->input;
        CALL_STD(VTableGet(device, 0x14), device, 4, &props);
    }
    {
        uint32_t device = pad->input;
        uint32_t low = props.out0;
        uint32_t high = props.out1;
        int32_t below = (int32_t)(high + low * 2u);
        int32_t above = (int32_t)(low + high * 2u);
        pad->ready = 1;
        pad->up_below = (uint32_t)(below / 3);
        pad->has_state = 0;
        pad->down_above = (uint32_t)(above / 3);
        if (CALL_STD(VTableGet(device, 0x1c), device) != 0)
            pad->has_state = 0;
        else
            pad->has_state = 1;
    }
    return 0;
}

/* Reads the DirectInput device state into the current half of the pad's buttons,
   acquiring the device first when needed. */
static void Clear_Buttons(DirectPad *self)
{
    volatile uint32_t *down = (volatile uint32_t *)&self->buttons.down[self->buttons.current][0];
    for (int i = 0; i < 0x40; i++) {
        down[i] = 0;
    }
}

GAME_FN(0x548950, THISCALL, uint32_t, DirectPad_Poll, (DirectPad *self)) {
    uint8_t *buf = (uint8_t *)guest_frame() + 0x8;

    if (self->ready == 0) {
        CALL(DirectPad_Open, self);
        if (self->ready == 0) return 1;
    }

    self->buttons.current = 1 - self->buttons.current;

    if (self->has_state == 0) {
        Clear_Buttons(self);
        self->has_state = 0;
        return 1;
    }

    for (;;) {
        uint32_t device = self->input;
        uint32_t *vtbl = *(uint32_t **)(uintptr_t)device;
        CALL_STD(vtbl[0x19], device);

        device = self->input;
        vtbl = *(uint32_t **)(uintptr_t)device;
        uint32_t hr = CALL_STD(vtbl[9], device, 0x50, buf);

        if (hr == 0x8007001e) {         /* DIERR_NOTACQUIRED */
            device = self->input;
            vtbl = *(uint32_t **)(uintptr_t)device;
            uint32_t acquired = CALL_STD(vtbl[7], device);
            if (acquired != 0) {
                self->has_state = 0;
                Clear_Buttons(self);
                return 1;
            }
            if (self->has_state != 0) continue;
            break;
        }
        if (hr != 0) {
            Clear_Buttons(self);
            self->has_state = 0;
            return 1;
        }
        break;
    }

    int32_t axis = FIELD(int32_t, buf, 4);
    uint8_t *slot = (uint8_t *)self + (self->buttons.current << 8);
    slot[8] = axis < self->up_below;

    axis = FIELD(int32_t, buf, 4);
    slot = (uint8_t *)self + (self->buttons.current << 8);
    slot[9] = axis > self->down_above;

    axis = FIELD(int32_t, buf, 0);
    slot = (uint8_t *)self + (self->buttons.current << 8);
    slot[10] = axis < self->left_below;

    axis = FIELD(int32_t, buf, 0);
    slot = (uint8_t *)self + (self->buttons.current << 8);
    slot[11] = axis > self->right_above;

    if ((int32_t)self->button_count > 0) {
        int32_t i = 0;
        do {
            uint8_t pressed = buf[0x30 + i] & 0x80;
            uint8_t *slot = (uint8_t *)self + (self->buttons.current << 8);
            slot[0xc + i] = pressed;
            i++;
        } while (i < (int32_t)self->button_count);
    }

    return 0;
}

/* returns 1 for codes 0x100..0x108, otherwise may lazily probe the object at self+0x24 once */
GAME_FN(0x548ac0, THISCALL, uint32_t, DirectPad_OnMessage, (uint8_t *self, uint32_t arg1, uint32_t code, uint32_t val, uint32_t arg4)) {
    if (code >= 0x100 && code <= 0x108) {
        return 1;
    }
    if (code == 0x1c && val != 0 && FIELD(uint8_t, self, 0x298) == 0) {
        uint32_t obj = FIELD(uint32_t, self, 0x24);
        if (obj != 0) {
            uint32_t *vtbl = *(uint32_t **)obj;
            FIELD(uint8_t, self, 0x298) = (CALL_THIS(vtbl[7], vtbl, obj) == 0);
        }
    }
    return 0;
}

typedef struct LazyRef LazyRef;

struct LazyRef {
    uint8_t active;   /* 0x00 */
    uint8_t pad[3];   /* 0x01 */
    uint32_t obj;     /* 0x04 */
};
_Static_assert(offsetof(LazyRef, active) == 0 && offsetof(LazyRef, obj) == 4, "LazyRef");

/* Lets go of the current object if there is one, then builds a fresh DirectInput and marks it active. */
GAME_FN(0x548b20, THISCALL, uint32_t, DirectInput_Recreate, (LazyRef *self)) {
    uint8_t was_active = self->active;
    self->active = 0;

    if (was_active) {
        uint32_t old = self->obj;
        self->obj = 0;
        if (old != 0) {
            uint32_t *vtbl = *(uint32_t **)old;
            CALL_THIS(*(uint32_t *)vtbl, old, 1);
        }
    } else {
        self->obj = 0;
    }

    uint32_t obj = CALL(Mem_Alloc, 0x10);
    if (obj != 0) {
        obj = CALL(DirectInput_Construct, obj);
    }

    self->obj = obj;
    self->active = 1;
    return obj;
}
