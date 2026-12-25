#include "../decomp.h"

GAME_FN(0x44ba90, CDECLCALL, void, DuelField_ResetHover, (void)) {
    FIELD(uint32_t, GAME_VAR(uint32_t *, ADDR(DuelField_Instance)), 0x1320) = 0;
}
