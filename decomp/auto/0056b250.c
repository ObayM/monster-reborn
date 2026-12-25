#include "../types/duel.h"

/* The spot of the card linked to this one as an equip or the like, 0xffff if there is none */
GAME_FN(0x56b250, CDECLCALL, uint32_t, Place_FindEquipped, (uint32_t player, uint32_t place)) {
    uint32_t self = ADDR(Place_Card) + place * 0x90u + (player & 1u) * 0xd44u;
    if ((*(volatile uint32_t *)self & 0xfffu) == 0) {
        return (place & 0xffff0000u) | 0xffffu;
    }

    uint32_t other_player = 0;
    do {
        uint32_t other_place = 0;
        do {
            uint32_t found = ADDR(Place_Card) + (other_player & 1u) * 0xd44u + other_place * 0x90u;
            if ((*(volatile uint32_t *)found & 0xfffu) != 0 &&
                (*(volatile uint8_t *)(found + 0x06u) & 2u) != 0) {
                uint32_t count = *(volatile uint16_t *)(found + 0x0au);
                uint32_t i = 0;
                while (i < count) {
                    switch (*(volatile uint8_t *)(found + 0x4cu + i * 2u) & 0x0fu) {
                        case LINK_EQUIP:
                        case LINK_TARGET:
                        case LINK_EQUIP_MARK:
                        case LINK_ABSORBED:
                        case LINK_WHILE_OUT:
                        case 7:
                        case LINK_FIELD:
                            if (*(volatile uint16_t *)(found + 0x0cu + i * 2u) ==
                                (uint16_t)(((place & 0xffu) << 8) | (player & 0xffu))) {
                                return (other_place << 8) | other_player;
                            }
                            break;
                        default:
                            break;
                    }
                    i++;
                }
            }
            other_place++;
        } while (other_place < 5u);
        other_player++;
    } while (other_player < 2u);

    return 0xffffu;
}
