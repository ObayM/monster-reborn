#include "../decomp.h"

/* destructor: resets vtables, calls base cleanup, frees owned buffer if flagged */
GAME_FN(0x497890, THISCALL, void, Canvas_Destruct, (uint32_t *self)) {
    self[0] = ADDR(Canvas_BaseVtable);
    CALL(Canvas_Release, self);
    self[7] = ADDR(OwnedArray_RowsVtable);
    if (self[8] != 0 && *(uint8_t *)(self + 9) != 0) {
        CALL(Mem_Free, self[8]);
        *(uint8_t *)(self + 9) = 0;
    }
    self[8] = 0;
}
