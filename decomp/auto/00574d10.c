#include "../decomp.h"

/* Scans per-player board entries and triggers card status checks and auxiliary table updates */
GAME_FN(0x574d10, CDECLCALL, uint32_t, sub_574d10, (uint32_t param1, int32_t param2, uint32_t param3)) {
    uint32_t idx = (uint32_t)param2 * 0x90u + (param1 & 1u) * 0xd44u;
    uint16_t initial_count = *(const volatile uint16_t *)(uintptr_t)(0x00a55d7eu + idx);

    if (initial_count != 0) {
        uint32_t p = 0x00a55dc0u + idx;
        uint32_t counter = 0;

        do {
            uint8_t type = (*(const volatile uint8_t *)(uintptr_t)p) & 0x0fu;
            uint16_t w = *(const volatile uint16_t *)(uintptr_t)(p - 0x40u);
            uint32_t uVar7 = (uint32_t)(w & 0xffu);
            uint32_t uVar6 = (uint32_t)((w >> 8) & 0xffu);

            if (type == 1u || type == 4u || type == 5u) {
                uint32_t idx2 = uVar6 * 0x90u + (uVar7 & 1u) * 0xd44u;
                if ((*(const volatile uint32_t *)(uintptr_t)(0x00a55d74u + idx2) & 0xfffu) != 0u) {
                    CALL_CDECL(0x577840, uVar7, uVar6, 0, 0);
                }
            } else if (type == 2u || type == 6u || type == 7u || type == 8u) {
                uint32_t idx2 = uVar6 * 0x90u + (uVar7 & 1u) * 0xd44u;
                uint32_t card_id = CALL_CDECL(
                    0x4022e0,
                    (uint32_t)(*(const volatile uint16_t *)(uintptr_t)(0x00a55d74u + idx2) & 0xfffu)
                ) & 0xffffu;

                if (card_id == 0x4dcu || card_id == 0x589u) {
                    if ((*(const volatile uint8_t *)(uintptr_t)(0x00a55e00u + idx2) & 0x20u) == 0u) {
                        CALL_CDECL(0x577840, uVar7, uVar6, 0, 0);
                    }
                } else if (card_id == 0x15cu || card_id == 0x447u) {
                    if ((*(const volatile uint8_t *)(uintptr_t)(0x00a55e00u + idx2) & 0x20u) == 0u &&
                        param3 != 0u) {
                        CALL_CDECL(0x577840, uVar7, uVar6, 0, 0);
                    }
                }
            }

            counter++;
            p += 2;
        } while ((int32_t)counter <
                 (int32_t)(uint16_t)(*(const volatile uint16_t *)(uintptr_t)(0x00a55d7eu + idx)));
    }

    uint32_t result = (uint32_t)param2;
    if (param2 < 5) {
        result = CALL_CDECL(0x574b50, param1, param2);
    }
    return result;
}
