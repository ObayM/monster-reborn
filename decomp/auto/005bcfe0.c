#include "../decomp.h"

/* builds a leading word plus count words into a stack buffer and passes it to 0x5bcd60 */
GAME_FN(0x5bcfe0, CDECLCALL, uint32_t, BuildWordBuffer_5bcfe0,
        (uint32_t param1, uint32_t param2, uint32_t param3, int32_t count))
{
    uint16_t local[8];

    local[0] = (uint16_t)param2;
    if (count > 0) {
        const uint8_t *src = (const uint8_t *)(uintptr_t)param3;
        int32_t i;
        for (i = 0; i < count; ++i) {
            local[i + 1] = (uint16_t)((uint16_t)src[i * 2] |
                                      ((uint16_t)src[i * 2 + 1] << 8));
        }
    }
    return CALL_CDECL(0x5bcd60, param1, 0xb, local, (uint32_t)count + 1u);
}
