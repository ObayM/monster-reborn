#include "../decomp.h"

/* counts from 1, 0 if it isn't there */
GAME_FN(0x56cb40, CDECLCALL, int32_t, Grave_FindCard, (uint32_t player, uint32_t *card)) {
    uint32_t offset = (player & 1u) * 0xd44u;
    volatile uint8_t *grave_count = (volatile uint8_t *)(ADDR(Player_GraveCount) + offset);
    volatile uint32_t *grave_entry = (volatile uint32_t *)(ADDR(Player_Grave) + offset);
    uint32_t i = 0;

    if (*grave_count == 0)
        return 0;

    for (;;) {
        uint32_t version = CALL(Duel_GetVersion);
        uint32_t entry = *grave_entry;
        uint32_t target = *(volatile uint32_t *)card;
        int32_t matched;

        if ((int32_t)version <= 1000)
            matched = ((entry ^ target) & 0xfffu) == 0;
        else
            matched = target == entry;

        if (matched)
            return (int32_t)(i + 1);

        ++i;
        ++grave_entry;

        if ((int32_t)i < (int32_t)*grave_count)
            continue;

        return 0;
    }
}
