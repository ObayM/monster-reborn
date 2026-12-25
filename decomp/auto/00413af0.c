#include "../decomp.h"

/* sets state to 2 on the global object and stores a value at +0x1c, clearing +0x14 if the old value was negative */
GAME_FN(0x413af0, CDECLCALL, void, AttackDisplay_SetAttacker, (int32_t value)) {
    int32_t base = GAME_VAR(int32_t, ADDR(AttackDisplay_Instance));
    int32_t old = FIELD(int32_t, base, 0x1c);
    FIELD(uint32_t, base, 0x10) = 2;
    if (old < 0) {
        FIELD(uint32_t, base, 0x14) = 0;
    }
    FIELD(int32_t, base, 0x1c) = value;
}
