#include "../decomp.h"

/* picks a next-state value in this+0x154 from the current state and a helper result; returns it only if the global object's vfunc 0x2c returns nonzero */
GAME_FN(0x481a20, THISCALL, int32_t, PhaseButtons_GetClicked, (uint8_t *self)) {
    int32_t r;
    FIELD(int32_t, self, 0x154) = -1;
    r = (int32_t)CALL(PhaseButtons_HitTest, self);
    if (FIELD(int32_t, self, 0x148) == 2 && r == 3) {
        if (CALL(Player_CanBattle, GAME_VAR(uint32_t, ADDR(Duel_Seats)) & 1) != 0) {
            FIELD(int32_t, self, 0x154) = r;
        }
    }
    if (FIELD(int32_t, self, 0x148) == 3 && r == 4) {
        FIELD(int32_t, self, 0x154) = r;
    } else if (r == 5) {
        FIELD(int32_t, self, 0x154) = r;
    }
    {
        uint32_t obj = (uint32_t)Mouse_Object;
        uint32_t fn = FIELD(uint32_t, (uint8_t *)FIELD(uint32_t, (uint8_t *)obj, 0), 0x2c);
        uint32_t res = CALL_THIS(fn, obj);
        if ((res & 0xff) != 0) {
            return FIELD(int32_t, self, 0x154);
        }
    }
    return -1;
}
