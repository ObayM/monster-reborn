#include "../decomp.h"

/* counts from 1, 0 if it isn't there */
GAME_FN(0x56cb40, CDECLCALL, int32_t, Grave_FindCard, (uint32_t param_1, uint32_t *param_2)) {
    uint32_t mode = param_1 & 1u;
    uint32_t offset = mode * 0xd44u;
    volatile uint8_t *countp = (volatile uint8_t *)(ADDR(Player_GraveCount) + offset);
    volatile uint32_t *entryp = (volatile uint32_t *)(ADDR(Player_Grave) + offset);
    uint32_t i = 0;

    if (*countp == 0)
        return 0;

    for (;;) {
        uint32_t v = CALL(Duel_GetVersion);
        uint32_t entry = *entryp;
        uint32_t target = *(volatile uint32_t *)param_2;
        int32_t match;

        if ((int32_t)v <= 1000) {
            match = ((entry ^ target) & 0xfffu) == 0;
        } else {
            match = (target == entry);
        }

        if (match)
            return (int32_t)(i + 1);

        ++i;
        ++entryp;

        if ((int32_t)i < (int32_t)*countp)
            continue;

        return 0;
    }
}
