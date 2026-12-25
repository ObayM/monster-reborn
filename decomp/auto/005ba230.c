#include "../types/duel.h"

/* posts an event for every link on the chain, or with only_last for its last link alone */
GAME_FN(0x5ba230, CDECLCALL, uint32_t, Chain_ShowLinks, (Effect *links, uint32_t only_last)) {
    if (only_last) {
        uint32_t count = FIELD(uint16_t, links, 0x140);
        uint32_t scaled = count * 5;
        uint16_t from = *(uint16_t *)((uint8_t *)links + (int32_t)(scaled * 4) - 0x12);
        return CALL(Event_Post, ((scaled & 0xffff0000u) | from) << 15 | KIND_AMAZONESS_PALADIN,
                    (from >> 1) & 0x1f, count, 0);
    }

    uint32_t previous = 0;
    int32_t index = 0;
    while (index < FIELD(uint16_t, links, 0x140)) {
        uint16_t from = links[index].from;
        previous = CALL(Event_Post, ((previous & 0xffff0000u) | from) << 15 | KIND_SWORD_ARM_OF_DRAGON,
                        (from >> 1) & 0x1f, index + 1, 0);
        index++;
    }
    return previous;
}
