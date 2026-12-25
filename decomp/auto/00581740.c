#include "../decomp.h"

GAME_FN(0x581740, CDECLCALL, uint32_t, CanUse_Earthshaker, (void)) {
    uint32_t count = CALL(Field_CountMonstersIf, 1u, 1, 0) + CALL(Field_CountMonstersIf, 0u, 1, 0);
    return count != 0;
}
