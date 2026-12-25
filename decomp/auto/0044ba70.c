#include "../decomp.h"

/* stores a value into the duel screen's draw_mask field */
GAME_FN(0x44ba70, CDECLCALL, void, DuelField_SetDrawMask, (uint32_t value)) {
    FIELD(uint32_t, DuelField_Instance, 0x1314) = value;
}
