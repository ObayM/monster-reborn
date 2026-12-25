#include "../decomp.h"

/* sets state 0x100 at +0x410, then runs a chain of init steps with the given argument */
GAME_FN(0x47f5c0, THISCALL, uint32_t, sub_47f5c0, (uint32_t self, uint32_t arg)) {
    FIELD(uint32_t, self, 0x410) = 0x100;
    CALL(sub_47e1a0, self, 0x33);
    CALL(Objects_DispatchByMask, 1);
    CALL(ObjList_DispatchMasked, arg, 1);
    CALL(Status_Notify, self, arg);
    CALL(sub_47ed50, self, arg);
    CALL(IsoMap_Draw, self, arg);
    return CALL(sub_47f240, self, arg);
}
