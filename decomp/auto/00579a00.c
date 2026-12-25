#include "../decomp.h"

/* the Petit Moth to give up, if its cocoon is old enough */
GAME_FN(0x579a00, CDECLCALL, uint32_t, Target_GreatMoth, (void *param_1, uint32_t param_2)) {
    uint32_t edi = param_2 & 0xffu;
    uint32_t h = (param_2 >> 8) & 0xffu;
    uint32_t e = param_2 & 1u;
    uint32_t idx = e * 0xd44u + h * 0x90u;
    uint32_t targetId = *(uint16_t *)(ADDR(Place_Card) + idx) & 0xfffu;
    int32_t level;
    uint32_t id;
    uint32_t side;
    int32_t i;
    uint16_t count;

    if (targetId == 0) return 0;

    side = *(uint8_t *)((uint8_t *)param_1 + 2) & 1u;
    if (CALL(Place_CanTribute, side, edi, h) == 0) return 0;

    id = CALL(Card_Kind, (uint32_t)*(uint16_t *)param_1) & 0xffffu;
    if (id == 0x37) {
        level = 1;
    } else if (id == 0x38) {
        level = 3;
    } else if (id == 0x42) {
        level = 5;
    } else {
        return 0;
    }

    id = CALL(Card_Kind, targetId) & 0xffffu;
    if ((uint16_t)id != 0x115) return 0;

    count = *(uint16_t *)(ADDR(Place_LinkCount) + idx);
    if (count == 0) return 0;

    i = 0;
    do {
        uint8_t b = *(uint8_t *)(ADDR(Place_LinkKind) + idx + (uint32_t)i * 2u);
        if ((b & 0xfu) == 1u) {
            uint16_t w = *(uint16_t *)(ADDR(Place_LinkFrom) + idx + (uint32_t)i * 2u);
            uint32_t e2 = w & 1u;
            uint32_t h2 = ((uint32_t)w >> 8) & 0xffu;
            uint32_t idx2 = e2 * 0xd44u + h2 * 0x90u;
            uint32_t id2 = CALL(Card_Kind, *(uint16_t *)(ADDR(Place_Card) + idx2) & 0xfffu) & 0xffffu;

            if (id2 == 0x47) {
                uint32_t v = (*(uint8_t *)(ADDR(Place_Flags) + idx2) >> 2) & 0xfu;
                if ((int32_t)v > level) {
                    side = *(uint8_t *)((uint8_t *)param_1 + 2) & 1u;
                    if (CALL(Field_CountFreeZones, side) != 0) return 1;
                    side = *(uint8_t *)((uint8_t *)param_1 + 2) & 1u;
                    if (side == edi) {
                        if (CALL(Zone_IsUsable, edi, h) != 0) return 1;
                    }
                }
            }
        }
        i = i + 1;
        count = *(uint16_t *)(ADDR(Place_LinkCount) + idx);
    } while (i < (int32_t)count);

    return 0;
}
