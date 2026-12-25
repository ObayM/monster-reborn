#include "../decomp.h"

GAME_FN(0x5919b0, CDECLCALL, uint32_t, Fusion_CountMaterials, (uint32_t param_1)) {
    uint16_t id = (uint16_t)CALL(Card_Kind, param_1);
    if (id >= 2000) {
        id = (uint16_t)(id - 2000);
    }
    uint32_t p = ADDR(Fusion_Pairs);
    do {
        if (id == *(uint16_t *)p) {
            return 2;
        }
        p += 6;
    } while ((int32_t)p < 0x5ed048);
    p = ADDR(Fusion_Triples);
    do {
        if (id == *(uint16_t *)p) {
            return 3;
        }
        p += 8;
    } while ((int32_t)p < 0x5ed060);
    return 0;
}
