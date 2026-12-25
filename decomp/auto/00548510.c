#include "../decomp.h"

/* destructor-like cleanup: resets vtables, releases two cached objects, and restores base vtable */
GAME_FN(0x548510, THISCALL, uint32_t, DirectPad_Destruct, (uint32_t *self)) {
    uint32_t arg;
    uint32_t count;
    uint8_t oldFlag;
    uint32_t *obj;

    self[0] = ADDR(DirectPad_Vtable);
    *(uint32_t *)((uint8_t *)self + 0x208) = ADDR(DirectPad_MessageVtable);

    CALL(DirectPad_Release, self);

    arg = (-(uint32_t)(self != NULL)) & ((uint32_t)self + 0x208);
    CALL(WindowHandlers_RemoveForCurrentThread, arg);

    count = Pad_ListUsers - 1;
    Pad_ListUsers = count;
    if (count == 0) {
        oldFlag = Pad_ListOwned;
        Pad_ListOwned = 0;
        if (oldFlag == 0) {
            GAME_VAR(uint32_t *, ADDR(Pad_List)) = NULL;
        } else {
            obj = GAME_VAR(uint32_t *, ADDR(Pad_List));
            GAME_VAR(uint32_t *, ADDR(Pad_List)) = NULL;
            if (obj != NULL) {
                CALL_THIS(((uint32_t *)*obj)[0], obj, 1);
            }
        }
    }

    count = DirectInput_Users - 1;
    DirectInput_Users = count;
    if (count == 0) {
        oldFlag = DirectInput_Owned;
        DirectInput_Owned = 0;
        if (oldFlag == 0) {
            GAME_VAR(uint32_t *, ADDR(DirectInput_Object)) = NULL;
        } else {
            obj = GAME_VAR(uint32_t *, ADDR(DirectInput_Object));
            GAME_VAR(uint32_t *, ADDR(DirectInput_Object)) = NULL;
            if (obj != NULL) {
                CALL_THIS(((uint32_t *)*obj)[0], obj, 1);
            }
        }
    }

    return CALL(PadDevice_Destruct, self);
}
