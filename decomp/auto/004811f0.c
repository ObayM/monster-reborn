#include "../decomp.h"

/* shows the phase on the buttons that are on screen */
GAME_FN(0x4811f0, CDECLCALL, uint32_t, PhaseButtons_ShowCurrent, (uint32_t id, uint32_t param)) {
    return CALL(PhaseButtons_Show, Phase_Buttons, id, param);
}
