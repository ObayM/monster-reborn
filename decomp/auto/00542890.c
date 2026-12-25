#include "../decomp.h"

/* Returns FUN_005c5820(field_4) - field_2c, or 0 if field_4 is null */
GAME_FN(0x542890, THISCALL, int32_t, GameFile_Tell, (void *self)) {
    uint32_t val = FIELD(uint32_t, self, 0x4);
    if (val) {
        return (int32_t)CALL(Crt_FTell, val) - FIELD(int32_t, self, 0x2c);
    }
    return 0;
}
