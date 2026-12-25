#include "../types/duel.h"

/* whether an effect may be put on the chain: a lasting effect of a negated card on the table can't */
GAME_FN(0x57ee80, CDECLCALL, uint32_t, Effect_CanQueue, (uint32_t desc, uint32_t serial, uint32_t value)) {
    uint16_t effect[10];    /* an Effect filled in word by word: id, from, flags, targets[5], value */
    uint16_t from;          /* the from word: player, place, index, part, by_other */
    uint32_t place, player;

    effect[3] = 0;          /* targets */
    effect[4] = 0;
    effect[5] = 0;
    effect[6] = 0;
    effect[7] = 0;
    effect[0] = desc;       /* id */
    from = (uint16_t)(((((desc >> 24 & 1) << 2 | (desc >> 21 & 3)) << 6 | (desc >> 25 & 0x3f)) << 5 | (desc >> 16 & 0x1f)) << 1);
    from = (uint16_t)(from | (desc >> 31 & 1));
    effect[1] = from;
    effect[2] = (uint16_t)((serial & 0xff) << 5);   /* flags.serial */
    effect[8] = value;
    effect[9] = value >> 16;

    if ((from & 0x3000) == 0x1000 && (from & 0x3e) <= 0x14) {   /* part 1, a place on the table */
        place = (from >> 1) & 0x1f;
        player = from & 1;
        if ((GAME_VAR(uint8_t, ADDR(Place_State) + place * 0x90 + player * 0xd44) & (1 << PLACE_FLAG_NEGATED)) != 0)
            return 0;
    }
    return CALL(Effect_CanUse, (uint32_t)(uintptr_t)effect, 0);
}
