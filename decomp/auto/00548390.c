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
