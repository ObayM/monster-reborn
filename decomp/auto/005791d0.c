#include "../decomp.h"

/* scans one side's card table for a matching card and raises event 0xd when found */
GAME_FN(0x5791d0, CDECLCALL, uint32_t, sub_5791d0, (uint32_t param1, uint32_t param2, uint32_t param3))
{
    uint32_t side = param1 & 1;
    uint32_t off = side * 0xd44;
    uint32_t cur = 0x00a56574 + off;
    uint32_t w0 = (uint32_t)*(volatile uint16_t *)(0x00a55d68 + off);
    int32_t i = 0;

    if ((w0 & 0xff00) == 0) {
        return 0;
    }

    for (;;) {
        uint32_t intId = CALL_CDECL(0x402460, param2);
        uint32_t id = (uint32_t)*(volatile uint16_t *)(cur) & 0xfff;
        if (CALL_CDECL(0x5674e0, id, intId) != 0) {
            uint32_t entry = *(volatile uint32_t *)(cur);
            uint32_t value = ((entry >> 12) & 1) + ((entry >> 24) & 0x7f) * 2;
            CALL_CDECL(0x576110, param1, 0xd, value, param1, param3, 1, 0);
            return 1;
        }
        {
            uint32_t w = (uint32_t)*(volatile uint16_t *)(0x00a55d68 + off);
            i = i + 1;
            cur = cur + 4;
            if (!(i < (int32_t)(w >> 8))) {
                return 0;
            }
        }
    }
}
