#include "../decomp.h"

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
