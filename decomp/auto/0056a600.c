#include "../decomp.h"

GAME_FN(0x56a600, CDECLCALL, uint32_t, Place_MoveToBanished, (uint32_t param_1, uint32_t param_2)) {
    uint32_t sel = param_1 & 1;
    uint32_t offset = param_2 * 0x90 + sel * 0xd44;
    CALL(Banished_AddCard, ADDR(Place_Card) + offset, 0);
    CALL(Place_DropLinks, param_1, param_2);
    return CALL(Place_Clear, param_1, param_2);
}
