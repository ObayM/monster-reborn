#include "../decomp.h"

/* sets the current selection (id, param) on an object; resets state and notifies if the id changed */
GAME_FN(0x481230, THISCALL, void, PhaseButtons_Show, (uint32_t self, uint32_t id, uint32_t param)) {
    if (FIELD(uint32_t, self, 0x144) != id) {
        FIELD(uint32_t, self, 0x150) = 0;
        CALL(PhaseName_ShowTurn, self + 0x10, id);
        CALL(Sound_Play, 0x10000005, 0);
        FIELD(uint32_t, self, 0x144) = id;
        FIELD(uint32_t, self, 0x148) = param;
        return;
    }
    CALL(PhaseName_Show, self + 0x10, id, param);
    FIELD(uint32_t, self, 0x148) = param;
    FIELD(uint32_t, self, 0x144) = id;
    FIELD(uint32_t, self, 0x14c) = 0;
}
