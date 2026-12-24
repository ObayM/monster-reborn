#include "../decomp.h"

/* dispatches a card's action routine, with a per-card special-case table check */
GAME_FN(0x593970, CDECLCALL, uint32_t, sub_593970, (uint8_t *param_1, uint32_t param_2)) {
    uint32_t id = CALL_CDECL(0x4022e0, (uint32_t)*(uint16_t *)param_1) & 0xffff;

    if (id == 0x534 || id == 0x15c || id == 0x2d9 || id == 0x2da || id == 0x536) {
        uint32_t bits = *(uint16_t *)(param_1 + 2);
        uint32_t idx = ((bits >> 1) & 0x1f) * 0x24 + (bits & 1) * 0x351;
        if ((GAME_VAR(uint32_t, 0x00a55d74 + idx * 4) & 0xfff) == 0)
            return 1;
    }

    uint32_t flags = ((uint32_t)GAME_VAR(uint8_t, 0x00a54e5c) >> 1) & 3;
    uint32_t shift = param_1[2] & 1;
    if (((flags >> shift) & 1) != 0)
        return CALL_CDECL(0x5b3fa0, param_1, param_2, 0x5e);

    return CALL_CDECL(0x593440, param_1, param_2);
}
