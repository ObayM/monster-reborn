#include "../decomp.h"

/* the phase whose button was just clicked, or -1 */
GAME_FN(0x481a10, CDECLCALL, uint32_t, Phase_GetClicked, (void)) {
    return CALL(PhaseButtons_GetClicked, Phase_Buttons);
}
