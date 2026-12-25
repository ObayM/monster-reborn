#include "../decomp.h"

/* clears the count of frames the cursor has been resting still */
GAME_FN(0x44ba90, CDECLCALL, void, DuelField_ResetHover, (void)) {
    FIELD(uint32_t, DuelField_Instance, 0x1320) = 0;
}
