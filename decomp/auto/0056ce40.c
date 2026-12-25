#include "../decomp.h"

/* counts active entries in one of two 3396-byte game tables */
GAME_FN(0x56ce40, CDECLCALL, uint32_t, sub_56ce40, (uint32_t param_1, uint32_t param_2)) {
    uint32_t sel = param_1 & 1;
    uint32_t off = sel * 3396u;
    uint32_t result = 0;
    uint32_t i;
    uint8_t count = *(uint8_t *)(uintptr_t)(Player_BanishedCount + off);

    if (count == 0) {
        return 0;
    }
    for (i = 0; ; i++) {
        uint8_t b = *(uint8_t *)(uintptr_t)(Player_BanishedHow + off + 2 * i);
        if (b == 0x80) {
            if (param_2 != 0) {
                result++;
            }
        } else {
            uint32_t w = *(uint16_t *)(uintptr_t)(Player_Banished + off + 4 * i);
            uint32_t r = CALL(Card_Type, w & 0xfff);
            if ((uint16_t)r < 0x15) {
                result++;
            }
        }
        uint32_t end = *(uint8_t *)(uintptr_t)(Player_BanishedCount + off);
        if (!((int32_t)(i + 1) < (int32_t)end)) break;
    }
    return result;
}
