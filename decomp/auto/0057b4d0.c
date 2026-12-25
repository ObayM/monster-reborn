#include "../decomp.h"

/* Tests a flag/byte combination and looks up a 12-bit value in a global table */
GAME_FN(0x57b4d0, CDECLCALL, uint32_t, sub_57b4d0, (uint32_t param1, uint32_t param2)) {
    uint32_t lowByte = param2 & 0xff;
    uint32_t tableIndex = (param2 >> 8) & 0xff;
    uint32_t flag = *(uint8_t *)(param1 + 2) & 1;

    if (flag != lowByte &&
        (int32_t)tableIndex >= 5 && (int32_t)tableIndex <= 10) {
        uint32_t side = lowByte & 1;
        uint32_t index = tableIndex * 0x24 + side * 0x351;
        uint32_t value = ((uint32_t *)&GAME_VAR(uint32_t, Place_Card))[index];
        return (value & 0xfff) != 0;
    }
    return 0;
}
