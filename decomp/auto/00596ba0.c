#include "../decomp.h"

GAME_FN(0x596ba0, CDECLCALL, uint32_t, Ask_DesGardius, (uint8_t *obj, uint32_t param2)) {
    uint16_t flags = *(uint16_t *)(obj + 2);
    *(uint16_t *)(obj + 2) = (uint16_t)((flags & 0xdfff) | 0x1000);
    uint32_t r = CALL(Ask_EquipTarget, obj, param2);
    flags = *(uint16_t *)(obj + 2);
    *(uint16_t *)(obj + 2) = (uint16_t)((flags & 0xefff) | 0x2000);
    return r;
}
