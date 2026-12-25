#include "../types/duel.h"

/* how many cards linked to this one are of the given kind */
GAME_FN(0x56d660, CDECLCALL, int32_t, Place_CountLinkedKind, (uint32_t player, int32_t place, int32_t kind))
{
    uint32_t stride = 0x90u * (uint32_t)place + 0xd44u * (player & 1);
    uint16_t wanted = (uint16_t)kind;
    int32_t matches = 0;

    if (*(uint16_t *)(uintptr_t)(ADDR(Place_LinkCount) + stride) == 0)
        return 0;

    int32_t i = 0;
    do {
        /* one entry of the link table: the kind in its low nibble, the card behind it 0x40 bytes earlier */
        uint8_t *link = (uint8_t *)(uintptr_t)(ADDR(Place_LinkKind) + stride + 2u * (uint32_t)i);
        uint8_t type = (uint8_t)(*link & 0x0f);
        uint16_t from = *(uint16_t *)(link - 0x40);
        if (type == LINK_EQUIP || type == LINK_TARGET || type == LINK_WHILE_OUT || type == 7 || type == LINK_FIELD) {
            uint32_t word = *(uint16_t *)(uintptr_t)(ADDR(Place_Card)
                + 0x90u * (uint32_t)((from >> 8) & 0xff) + 0xd44u * (uint32_t)(from & 1));
            word &= 0xfff;
            uint32_t card_kind = CALL(Card_Kind, word);
            if ((uint16_t)card_kind == wanted)
                matches++;
        }
        i++;
    } while (i < (int32_t)*(uint16_t *)(uintptr_t)(ADDR(Place_LinkCount) + stride));

    return matches;
}
