#include "../decomp.h"

/* calls Vector_InsertOwned on this->field8 with a flag (arg != 0); if the callee leaves the flag set, calls Mem_Free(arg) */
GAME_FN(0x566500, THISCALL, void, KeyBindings_Append, (void *self, int arg)) {
    struct { char flag; char pad[3]; int val; } loc;
    loc.flag = (arg != 0);
    loc.val = arg;
    CALL(Vector_InsertOwned, self, FIELD(uint32_t, self, 8), 1, &loc);
    if (loc.flag != 0) {
        CALL(Mem_Free, loc.val);
    }
}
