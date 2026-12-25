#include "../decomp.h"

GAME_FN(0x568fa0, CDECLCALL, uint32_t, Deck_GetCard, (uint32_t param_1, uint32_t param_2, uint32_t param_3)) {
    uint32_t sel = param_1 & 1;
    uint32_t off = sel * 0xD44u;
    uint32_t count = (uint32_t)(*(uint16_t *)(0xA55D68u + off)) >> 8;
    uint32_t *entry = (uint32_t *)(0xA56574u + off);
    uint32_t i = 0;

    if (count != 0) {
        uint32_t target = param_2 & 0xffff;
        do {
            if ((*entry & 0xfff) == target) {
                CALL(Card_Copy, param_3, (uint32_t)entry);
                return 1;
            }
            i++;
            entry++;
        } while ((int32_t)i < (int32_t)count);
    }
    return 0;
}
