#include "../decomp.h"

/* append a card entry to one of two per-side tables (selected by bit 12), skipping ids 0x780-0x783 */
GAME_FN(0x56c590, CDECLCALL, void, Card_AppendEntry_56c590, (uint32_t *param_1)) {
    uint32_t v = *param_1;
    uint32_t side = (v >> 12) & 1;
    uint16_t *counter = (uint16_t *)(0xa55d6a + side * 0xd44);
    uint32_t cnt = *(uint8_t *)counter;
    uint32_t *dst = (uint32_t *)(0xa566f0 + (cnt + side * 0x351) * 4);

    if ((v & 0xfff) != 0) {
        uint16_t id = (uint16_t)CALL_CDECL(0x4022e0, v & 0xfff);
        if (id < 0x780 || (uint16_t)CALL_CDECL(0x4022e0, *param_1 & 0xfff) > 0x783) {
            uint32_t w;
            CALL_CDECL(0x5675c0, dst, param_1);
            w = *counter;
            *counter = (uint16_t)((((w + 1) ^ w) & 0xff) ^ w);
        }
    }
}
