#include "../types/pad.h"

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
