#include "../cards.h"

/* Shuffles the event's flagged set monsters: the seed picks their new order, and links and card views follow */
GAME_FN(0x40afc0, CDECLCALL, uint32_t, Command_ShuffleFlaggedPlaces, (void)) {
    uint32_t player;
    uint32_t seed;
    uint16_t flags;
    uint32_t step;
    uint32_t moving;

    seed = ((Event_Arg2 & 0xffffu) << 16) | (uint32_t)Event_Arg1;
    flags = Event_Arg3;
    player = (Event_Current & 0xffffu) >> 15;
    step = Command_State & 0x7fu;

    if (step == 0) {
        uint32_t target[5];
        uint32_t source[5];
        uint8_t saved[0x2d0];       /* room for five places of 0x90 bytes */
        int count;
        int i;
        int j;
        int pick;
        uint32_t swap;
        uint32_t carried;
        uint32_t old_spot;
        uint32_t new_spot;
        uint32_t base;
        uint32_t offset;
        uint32_t view;
        uint32_t *entry;
        uint32_t *vtbl;
        uint32_t card_id;
        uint32_t state;
        uint32_t next;

        count = 0;
        for (i = 0; i < 5; i++) {
            if (((flags >> i) & 1) != 0) {
                target[count] = i;
                source[count] = i;
                count++;
            }
        }
        if (count < 2)
            return END_COMMAND();

        CALL(Rand_SetSeed, seed);

        for (i = count - 1; i > 0; i--) {
            pick = (int32_t)CALL(Rand_Range, i + 1);
            swap = target[i];
            target[i] = target[pick];
            target[pick] = swap;
        }

        /* the cards first move to scratch places of player + 2, so the places can be refilled in the new order */
        carried = 0;
        for (j = 0; j < count; j++) {
            old_spot = (carried & 0xffff0000u) | (source[j] & 0xff);
            old_spot <<= 8;
            new_spot = old_spot | (player + 2);
            carried = CALL(Field_RepointLinks, old_spot | player, new_spot);
        }

        base = player * 0xd44u;     /* bytes per player */

        for (j = 0; j < count; j++) {
            offset = source[j] * 0x90u;
            CALL(MemCopy, (uint32_t *)(saved + offset), (uint32_t *)(ADDR(Place_Card) + base + offset), 0x90u);
        }
        for (i = 0; i < count; i++) {
            offset = target[i] * 0x90u;
            CALL(MemCopy, (uint32_t *)(ADDR(Place_Card) + base + offset), (uint32_t *)(saved + source[i] * 0x90u), 0x90u);
        }

        for (i = 0; i < count; i++)
            CALL(Field_RepointLinks, (source[i] << 8) | (player + 2), (target[i] << 8) | player);

        for (i = 0; i < 5; i++) {
            if (((flags >> i) & 1) == 0)
                continue;
            view = CALL(CardViews_Get, player, PLACE_MONSTER, i);
            if (view == 0)
                continue;
            entry = (uint32_t *)view;
            vtbl = (uint32_t *)entry[0];
            card_id = *(uint32_t *)(ADDR(Place_Card) + base + i * 0x90u) & 0xfff;
            CALL_THIS(vtbl[4], entry, card_id);
            entry[6] = 5;
            entry[7] = 0x200;
        }

        state = Command_State;
        next = state ^ (((state + 1u) ^ state) & 0x7f);
        Command_State = next;
        return next;
    } else if (step == 1) {
        moving = CALL(CardViews_AnyMoving, Duel_CardViews);
        if ((moving & 0xffu) != 0)
            return moving;

        return END_COMMAND();
    }

    return step - 1u;
}
