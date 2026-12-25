#include "../decomp.h"

GAME_FN(0x40caa0, CDECLCALL, void, Selection_Pick, (uint32_t value)) {
    GAME_VAR(uint16_t, Selection_Picked) = (uint16_t)value;
}
