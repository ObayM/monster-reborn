#include "../decomp.h"

/* Checks a computed baseline against qualifying entries in the slot table selected by bit 2 of the parameter. */
GAME_FN(0x5b4d40, CDECLCALL, uint32_t, sub_5b4d40, (uint8_t *param)) {
    uint32_t b = (*(volatile uint8_t *)(param + 2)) & 1u;
    if (CALL_CDECL(0x5709d0, 1u - b, 0x3ca) != 0) {
        return 0;
    }

    b = (*(volatile uint8_t *)(param + 2)) & 1u;
    uint32_t threshold = CALL_CDECL(0x5affd0, b, b, 0xffffffffu, 1, 0);

    uint32_t esi = 0;
    uint32_t idx = 0;
    do {
        uint32_t bb = (*(volatile uint8_t *)(param + 2)) & 1u;
        uint32_t a = (0u - bb - 1u) & 1u;
        uint32_t off = esi + a * 0xd44u;

        if ((*(uint32_t *)(0xa55d74u + off) & 0xfffu) != 0 &&
            (*(uint8_t *)(0xa55d7au + off) & 1u) == 0) {
            uint32_t r = CALL_CDECL(0x56f690, a, idx);
            if ((int32_t)r < (int32_t)threshold) {
                return 1;
            }
        }

        esi += 0x90u;
        idx++;
    } while (esi < 0x2d0u);

    return 0;
}
