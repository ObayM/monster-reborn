#include "../decomp.h"

/* returns a lazily-initialized global, initializing it once when it is still -1 */
GAME_FN(0x4a60a0, CDECLCALL, int32_t, Display_GetColorDepth, (void)) {
    if (Display_ColorDepth == -1) {
        CALL(Display_ReadColorDepth);
    }
    return Display_ColorDepth;
}
