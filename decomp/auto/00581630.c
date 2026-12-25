#include "../decomp.h"

/* scans one selected table output entry and reports whether any value decodes to type 0x16 */
GAME_FN(0x581630, CDECLCALL, uint32_t, sub_581630, (uint8_t *obj)) {
    uint8_t *table8 = (uint8_t *)&GAME_VAR(uint8_t, Player_GraveCount);
    uint8_t *table16 = (uint8_t *)&GAME_VAR(uint16_t, Player_Grave);

    uint32_t c = obj[2] & 1u;
    uint32_t block = (-1u - c) & 1u;
    uint8_t count = table8[block * 0xD44u];

    if (count == 0)
        return 0;

    uint32_t i = 0;
    for (;;) {
        uint32_t val = (uint32_t)(*(uint16_t *)(table16 + block * 0xD44u + i * 4u)) & 0xFFFu;
        uint32_t result = CALL(Card_Type, val);

        if ((uint16_t)result == 0x16u)
            return 1;

        c = obj[2] & 1u;
        i++;

        block = (-1u - c) & 1u;
        if ((int32_t)i >= (int32_t)table8[block * 0xD44u])
            break;
    }

    return 0;
}
