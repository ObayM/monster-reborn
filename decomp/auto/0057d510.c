#include "../decomp.h"

GAME_FN(0x57d510, CDECLCALL, int32_t, Cost_MutantMindmaster, (uint32_t param)) {
    uint32_t flags = *(uint16_t *)(param + 2);
    uint32_t index = ((flags & 1u) * 0xd44u) + (((flags >> 1) & 0x1fu) * 0x90u);

    if ((GAME_VAR(uint32_t, ADDR(Place_Card) + index) & 0xfffu) == 0) {
        return -1;
    }

    return (GAME_VAR(uint8_t, ADDR(Place_Flags) + index) & 2u) ? 1 : -1;
}
