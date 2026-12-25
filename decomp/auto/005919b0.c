#include "../decomp.h"

GAME_FN(0x5919b0, CDECLCALL, uint32_t, Fusion_CountMaterials, (uint32_t card)) {
    uint16_t id = (uint16_t)CALL(Card_Kind, card);
    if (id >= 2000) {
        id = (uint16_t)(id - 2000);
    }
    for (uint8_t *entry = (uint8_t *)ADDR(Fusion_Pairs); entry < (uint8_t *)ADDR(Fusion_Triples); entry += 6) {
        if (id == *(uint16_t *)entry) return 2;
    }
    for (uint8_t *entry = (uint8_t *)ADDR(Fusion_Triples); entry < (uint8_t *)ADDR(Ritual_List); entry += 8) {
        if (id == *(uint16_t *)entry) return 3;
    }
    return 0;
}
