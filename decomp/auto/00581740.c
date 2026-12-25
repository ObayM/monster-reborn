#include "../decomp.h"

GAME_FN(0x581740, CDECLCALL, uint32_t, CanUse_Earthshaker, (void)) {
    uint32_t a = CALL(Field_CountMonstersIf, 1u, 1, 0);
    uint32_t b = CALL(Field_CountMonstersIf, 0u, 1, 0);
    return (a + b) != 0;
}
