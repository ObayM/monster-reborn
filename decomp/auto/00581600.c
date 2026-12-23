#include "../decomp.h"

/* calls two helpers with the struct's 16-bit id and a flag byte, returns whether the result is >= 5 */
GAME_FN(0x581600, CDECLCALL, uint32_t, sub_581600, (uint8_t *param)) {
    uint32_t id = CALL_CDECL(0x4022e0, (uint32_t)*(uint16_t *)param, 0);
    uint32_t sel = param[2] & 1;
    uint32_t r = CALL_CDECL(0x599e30, sel, id);
    return (int32_t)r >= 5;
}
