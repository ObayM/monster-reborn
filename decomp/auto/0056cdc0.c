#include "../decomp.h"

/* counts entries in one player slot whose Bits lookup result is below 0x15 */
GAME_FN(0x56cdc0, CDECLCALL, int32_t, sub_56cdc0, (uint32_t param_1)) {
    uint32_t idx = param_1 & 1;
    uint32_t stride = idx * 3396u; /* 0xd44 */
    uint32_t count = *(volatile uint8_t *)(Player_GraveCount + stride);
    int32_t result = 0;

    if (count != 0) {
        uint32_t i = 0;
        uint32_t addr = Player_Grave + stride;

        for (;;) {
            uint32_t value = (uint32_t)(*(volatile uint16_t *)addr) & 0xfff;
            uint32_t r = CALL(Card_Type, value);
            if ((uint16_t)r < 0x15) {
                result++;
            }

            count = *(volatile uint8_t *)(Player_GraveCount + stride);
            i++;
            addr += 4;
            if ((int32_t)i >= (int32_t)count) {
                break;
            }
        }
    }

    return result;
}
