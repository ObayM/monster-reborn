#include "../decomp.h"

GAME_FN(0x40caa0, CDECLCALL, void, Selection_Pick, (uint32_t value)) {
    Selection_Picked = (uint16_t)value;
}
