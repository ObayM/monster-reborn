#include "../decomp.h"

/* Searches two 5-slot banks for an entry matching the encoded pair, returning (slot << 8) | bank or 0xffff. */
GAME_FN(0x56b250, CDECLCALL, uint32_t, sub_56b250, (uint32_t param_1, uint32_t param_2)) {
    uint32_t gate = Place_Card + param_2 * 0x90u + (param_1 & 1u) * 0xd44u;
    if ((*(volatile uint32_t *)gate & 0xfffu) == 0) {
        return (param_2 & 0xffff0000u) | 0xffffu;
    }

    uint32_t outer = 0;
    do {
        uint32_t inner = 0;
        do {
            uint32_t field = Place_Card + (outer & 1u) * 0xd44u + inner * 0x90u;
            if ((*(volatile uint32_t *)field & 0xfffu) != 0 &&
                (*(volatile uint8_t *)(field + 0x06u) & 2u) != 0) {
                uint32_t count = *(volatile uint16_t *)(field + 0x0au);
                uint32_t i = 0;
                while (i < count) {
                    uint8_t entry = *(volatile uint8_t *)(field + 0x4cu + i * 2u);
                    switch (entry & 0x0fu) {
                        case 1:
                        case 2:
                        case 4:
                        case 5:
                        case 6:
                        case 7:
                        case 8:
                            if (*(volatile uint16_t *)(field + 0x0cu + i * 2u) ==
                                (uint16_t)(((param_2 & 0xffu) << 8) | (param_1 & 0xffu))) {
                                return (inner << 8) | outer;
                            }
                            break;
                        default:
                            break;
                    }
                    i++;
                }
            }
            inner++;
        } while (inner < 5u);
        outer++;
    } while (outer < 2u);

    return 0xffffu;
}
