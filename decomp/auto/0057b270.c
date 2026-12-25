#include "../decomp.h"

GAME_FN(0x57b270, CDECLCALL, uint32_t, Target_RemoveTrap, (uint32_t unused, uint32_t param_2)) {
    uint32_t low = param_2 & 1;
    uint32_t high = (param_2 >> 8) & 0xff;
    uint32_t offset = high * 0x90 + low * 0xd44;
    uint8_t *entry = (uint8_t *)ADDR(Place_Card) + offset;
    uint32_t value = *(uint16_t *)entry & 0xfff;

    if (value != 0 &&
        (int32_t)high >= 5 &&
        (int32_t)high <= 10 &&
        (*(uint8_t *)(entry + 6) & 2) != 0) {
        uint32_t result = CALL(Card_Type, value);
        return (uint16_t)result == 0x15 ? 1 : 0;
    }
    return 0;
}
