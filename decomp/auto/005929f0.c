#include "../decomp.h"

GAME_FN(0x5929f0, CDECLCALL, uint32_t, Effect_PushPlace, (uint32_t param_1, uint32_t param_2, uint32_t param_3)) {
    uint32_t sel = param_2 & 1;
    uint32_t idx = sel + sel * 2;
    idx = idx + idx * 8;
    idx <<= 1;
    idx -= sel;
    idx <<= 4;
    idx += sel;

    uint32_t tableOff = param_3 + param_3 * 8;
    tableOff <<= 4;

    uint8_t lo = (uint8_t)(((param_3 & 0xff) << 4) | (param_2 & 0xf));
    uint32_t value = *(uint32_t *)(ADDR(Place_Card) + tableOff + idx * 4);

    uint8_t hi = (uint8_t)((value >> 24) & 0x7f);
    hi = (uint8_t)(hi << 1);
    hi = (uint8_t)(hi + (uint8_t)((value >> 12) & 1));

    uint32_t packed = ((uint32_t)hi << 8) | lo;
    return CALL(Effect_PushTarget, param_1, packed);
}
