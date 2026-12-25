#include "../decomp.h"

/* calls Vector_InsertOwned with a (flag, value) local pair, then calls Mem_Free on the value if the callee left the flag set */
GAME_FN(0x4947a0, THISCALL, void, ThreadTable_PushEntry, (uint32_t self, uint32_t arg)) {
    struct { char flag; char pad[3]; uint32_t val; } loc;
    loc.flag = (arg != 0);
    loc.val = arg;
    CALL(Vector_InsertOwned, self, FIELD(uint32_t, self, 8), 1, (uint32_t)&loc);
    if (loc.flag != 0) {
        CALL(Mem_Free, loc.val);
    }
}
