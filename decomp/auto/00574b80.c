#include "../decomp.h"

/* scans a per-owner slot list backwards and posts a card event when a matching card is found */
GAME_FN(0x574b80, CDECLCALL, void, sub_574b80, (uint32_t arg1, uint32_t arg2))
{
    uint32_t flag = arg1 & 1u;
    uint32_t count = *(const uint16_t *)(uintptr_t)(0xa55d7eu + arg2 * 0x90u + flag * 0xd44u);
    int32_t idx = (int32_t)count - 1;
    if (idx < 0) {
        return;
    }
    uint32_t p = 0xa55dc0u + 2u * ((uint32_t)idx + arg2 * 0x48u + flag * 0x6a2u);
    for (;;) {
        uint8_t tag = *(const uint8_t *)(uintptr_t)p;
        uint16_t w = *(const uint16_t *)(uintptr_t)(p - 0x40u);
        if ((tag & 0x0fu) == 1u) {
            uint32_t low = (uint32_t)(w & 0xffu);
            uint32_t hi = (uint32_t)(w >> 8);
            uint32_t edi = hi * 0x90u + (low & 1u) * 0xd44u;
            uint32_t valid = *(const uint32_t *)(uintptr_t)(0xa55d74u + edi) & 0xfffu;
            if (valid != 0u &&
                (*(const uint8_t *)(uintptr_t)(0xa55d7au + edi) & 2u) != 0u &&
                (*(const uint8_t *)(uintptr_t)(0xa55e00u + edi) & 0x20u) == 0u) {
                uint32_t card_arg = (uint32_t)(*(const uint16_t *)(uintptr_t)(0xa55d74u + edi) & 0xfffu);
                uint32_t card = CALL_CDECL(0x4022e0, card_arg) & 0xffffu;
                uint32_t value;
                if (card == 0x42cu || card == 0x5eau) {
                    value = low;
                } else if (card == 0x4eau) {
                    value = (uint32_t)*(const uint16_t *)(uintptr_t)(0xa55d7cu + edi);
                } else {
                    goto next;
                }
                {
                    uint32_t ev1 = (arg1 != 0u ? 0x8000u : 0u) | 0x4du;
                    uint32_t ev2 = (((uint32_t)idx & 0xffu) << 8) | (arg2 & 0xffu);
                    uint32_t ev3 = (uint32_t)(*(const uint16_t *)(uintptr_t)(0xa55d74u + edi) & 0xfffu);
                    uint32_t ev4 = ((value & 0xffu) << 8) | 0x0du;
                    CALL_CDECL(0x5b9170, ev1, ev2, ev3, ev4);
                }
                return;
            }
        }
next:
        idx--;
        p -= 2u;
        if (idx < 0) {
            return;
        }
    }
}
