#include "../decomp.h"

/* checks the tile at (param_2, param_1&1); if it's an open, harmless tile, updates it and re-checks all tiles */
GAME_FN(0x59c8d0, CDECLCALL, void, Tile_Setup, (uint32_t param_1, uint32_t param_2)) {
    const uint8_t *base0 = (const uint8_t *)Place_Flags;
    uint32_t u = param_1 & 1;
    uint32_t idx = param_2 * 0x90 + u * 0xd44;
    uint16_t w = *(const uint16_t *)(base0 + idx);

    if ((w & 0x200) != 0)
        return;
    if ((uint8_t)(w & 0x3c) >= 0x10)
        return;

    uint32_t code = ((param_1 != 0) ? 0x8000 : 0) | 0x8b;

    if ((*(const uint8_t *)(base0 + (Place_State - 0xa55d7a) + idx) & 0x20) != 0) {
        CALL(Event_Post_5b9170, code, param_2, 1, 0);
        return;
    }

    uint32_t m = *(const uint16_t *)(base0 + (Place_Card - 0xa55d7a) + idx) & 0xfff;
    CALL(sub_578390, param_1, m, param_2);
    CALL(Event_Post_5b9170, code, param_2, 1, 0);

    for (uint32_t outer = 0; outer < 2; outer++) {
        for (uint32_t inner = 0; inner < 5; inner++) {
            const uint8_t *p = base0 + (outer & 1) * 0xd44 + inner * 0x90;

            if ((*(const uint32_t *)(p - 6) & 0xfff) == 0)
                continue;
            if ((*p & 2) == 0)
                continue;
            if ((uint16_t)CALL(Monster_Race, outer, inner) != 2)
                continue;
            if ((int32_t)CALL(Place_FindLink, outer, inner, param_1, param_2) < 0)
                continue;

            uint32_t ecx = ((param_2 & 0xff) << 8) | (param_1 & 0xff);
            uint32_t edx = ((inner & 0xff) << 8) | (outer & 0xff);
            CALL(Event_Post_Flag, param_1, ecx, edx, 6);
        }
    }
}
