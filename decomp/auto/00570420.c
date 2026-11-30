#include "../decomp.h"

/* checks a flag bit / state for a player slot, dispatching on a request type (11-15, else card index) */
GAME_FN(0x570420, CDECLCALL, uint32_t, sub_570420_570420, (uint32_t p1, uint32_t p2, int32_t p3)) {
    switch (p2) {
    case 0xb:
        if (p1 != (GAME_VAR(uint32_t, 0xa54e5c) & 1)) {
            if (CALL_CDECL(0x56d3c0, p1) == 0)
                return 0;
        }
        return 1;
    case 0xc:
        return 0;
    case 0xd: {
        uint32_t a = p1 & 1;
        return CALL_CDECL(0x570be0, p1, 0xa56574 + ((uint32_t)p3 + a * 849) * 4);
    }
    case 0xe:
        return 1;
    case 0xf: {
        uint32_t a = p1 & 1;
        uint32_t idx = (uint32_t)p3 + a * 849 * 2;
        uint32_t b = *(volatile uint8_t *)(0xa569e8 + idx * 2);
        if (b == 0x40)
            return (uint32_t)(*(volatile uint8_t *)(0xa569e9 + idx * 2) >> 1) & 1;
        if (b == 0x80)
            return 0;
        return 1;
    }
    default: {
        int32_t s = (int32_t)(p2 + (uint32_t)p3);
        if (s > 10) {
            uint32_t v = GAME_VAR(uint32_t, 0xa57840) & 0xffff;
            uint32_t ptr;
            if (p1 == (v & 1) && p2 == ((v >> 8) & 7))
                ptr = 0xa57864;
            else
                ptr = 0xa578f4;
            return (uint32_t)(*(volatile uint8_t *)(ptr + 6) >> 1) & 1;
        } else {
            uint32_t a = p1 & 1;
            uint32_t addr = 0xa55d7a + (uint32_t)s * 144 + a * 849 * 4;
            return (uint32_t)(*(volatile uint8_t *)addr >> 1) & 1;
        }
    }
    }
}
