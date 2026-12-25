#include "../decomp.h"

/* resets the object's vtable and tears down a shared global object when its reference count reaches zero */
GAME_FN(0x548310, THISCALL, void, PadList_Destruct, (void *self)) {
    uint32_t count;
    uint8_t flag;
    uint32_t obj;

    *(uint32_t *)self = ADDR(PadList_Vtable);

    count = DirectInput_Users - 1;
    DirectInput_Users = count;
    if (count != 0) {
        return;
    }

    flag = DirectInput_Owned;
    DirectInput_Owned = 0;
    if (flag == 0) {
        DirectInput_Object = 0;
        return;
    }

    obj = DirectInput_Object;
    DirectInput_Object = 0;
    if (obj == 0) {
        return;
    }

    CALL_THIS(*(uint32_t *)(*(uint32_t *)obj), (void *)obj, 1);
}
