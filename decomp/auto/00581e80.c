#include "../decomp.h"

GAME_FN(0x581e80, CDECLCALL, uint32_t, CanUse_GracefulDice, (uint8_t *param)) {
    int32_t n = (int32_t)CALL(Field_CountMonstersIf, (uint32_t)(param[2] & 1), 1, 0);
    return (uint32_t)(n > 0);
}
