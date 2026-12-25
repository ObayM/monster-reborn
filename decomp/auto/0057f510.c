#include "../decomp.h"

GAME_FN(0x57f510, CDECLCALL, uint32_t, CanUse_AxeOfDespair, (const uint8_t *param)) {
    uint16_t flags = *(const uint16_t *)(param + 2);
    if ((flags & 0x3000) == 0x2000) {
        uint32_t result = CALL(Field_CountTributes, flags & 1, 0xffffffffu);
        return (result != 0) ? 2u : 0u;
    }
    return 1u;
}
