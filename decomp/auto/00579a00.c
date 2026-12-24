#include "../decomp.h"

/* checks whether the unit at param_1 can attack the target described by param_2 */
GAME_FN(0x579a00, CDECLCALL, uint32_t, Unit_CheckAttack_579a00, (void *param_1, uint32_t param_2)) {
    uint32_t edi = param_2 & 0xffu;
    uint32_t h = (param_2 >> 8) & 0xffu;
    uint32_t e = param_2 & 1u;
    uint32_t idx = e * 0xd44u + h * 0x90u;
    uint32_t targetId = *(uint16_t *)(0xa55d74u + idx) & 0xfffu;
    int32_t level;
    uint32_t id;
    uint32_t side;
    int32_t i;
    uint16_t count;

    if (targetId == 0) return 0;

    side = *(uint8_t *)((uint8_t *)param_1 + 2) & 1u;
    if (CALL_CDECL(0x56a140, side, edi, h) == 0) return 0;

    id = CALL_CDECL(0x4022e0, (uint32_t)*(uint16_t *)param_1) & 0xffffu;
    if (id == 0x37) {
        level = 1;
    } else if (id == 0x38) {
        level = 3;
    } else if (id == 0x42) {
        level = 5;
    } else {
        return 0;
    }

    id = CALL_CDECL(0x4022e0, targetId) & 0xffffu;
    if ((uint16_t)id != 0x115) return 0;

    count = *(uint16_t *)(0xa55d7eu + idx);
    if (count == 0) return 0;

    i = 0;
    do {
        uint8_t b = *(uint8_t *)(0xa55dc0u + idx + (uint32_t)i * 2u);
        if ((b & 0xfu) == 1u) {
            uint16_t w = *(uint16_t *)(0xa55d80u + idx + (uint32_t)i * 2u);
            uint32_t e2 = w & 1u;
            uint32_t h2 = ((uint32_t)w >> 8) & 0xffu;
            uint32_t idx2 = e2 * 0xd44u + h2 * 0x90u;
            uint32_t id2 = CALL_CDECL(0x4022e0, *(uint16_t *)(0xa55d74u + idx2) & 0xfffu) & 0xffffu;

            if (id2 == 0x47) {
                uint32_t v = (*(uint8_t *)(0xa55d7au + idx2) >> 2) & 0xfu;
                if ((int32_t)v > level) {
                    side = *(uint8_t *)((uint8_t *)param_1 + 2) & 1u;
                    if (CALL_CDECL(0x56a000, side) != 0) return 1;
                    side = *(uint8_t *)((uint8_t *)param_1 + 2) & 1u;
                    if (side == edi) {
                        if (CALL_CDECL(0x569e10, edi, h) != 0) return 1;
                    }
                }
            }
        }
        i = i + 1;
        count = *(uint16_t *)(0xa55d7eu + idx);
    } while (i < (int32_t)count);

    return 0;
}
