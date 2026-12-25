#include "../decomp.h"

GAME_FN(0x56a290, CDECLCALL, int32_t, Field_CountTributes, (uint32_t param_1, uint32_t param_2)) {
    int32_t iVar3 = 0;
    if ((int32_t)CALL(Field_CountActiveBoth, 0x58a) > 0)
        return 0;
    for (uint32_t outer = 0; outer < 2; outer++) {
        uint32_t *puVar4 = (uint32_t *)(ADDR(Place_Card) + (outer & 1) * 0xd44);
        for (int32_t inner = 0; inner < 5; inner++) {
            if ((*puVar4 & 0xfff) != 0) {
                uint32_t key = ((uint32_t)inner << 8) | (outer & 0xff);
                if (key != param_2) {
                    iVar3 += (int32_t)CALL(Place_CanTribute, param_1, outer, inner);
                }
            }
            puVar4 += 0x24;
        }
    }
    return iVar3;
}
