#include "../decomp.h"

/* returns true when arg3 is zero and Grave_CountMonsters(bit1 of *(byte*)(arg1+2)) > 0 */
GAME_FN(0x583340, CDECLCALL, uint32_t, sub_583340, (uint32_t param_1, uint32_t param_2, int32_t param_3)) {
    int32_t iVar1;

    if (param_3 != 0) {
        return 0;
    }
    iVar1 = (int32_t)CALL(Grave_CountMonsters, FIELD(uint8_t, param_1, 2) & 1);
    return (uint32_t)(0 < iVar1);
}
