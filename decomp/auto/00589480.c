#include "../types/events.h"

/* Reveals every face-down card on the table for a moment, then turns them back down */
GAME_FN(0x589480, CDECLCALL, uint32_t, Run_PeekAtFaceDown, (Effect *effect)) {
    if (effect->negated) {
        return (uint32_t)(uintptr_t)effect & 0xFFFF0000u;
    }

    int32_t shown[22];
    uint32_t pass = 0;
    do {
        /* the other player's side first, then this one's */
        uint32_t side;
        if (pass == 0) {
            side = 1u - (FIELD(uint8_t, effect, 2) & 1u);
        } else {
            side = FIELD(uint8_t, effect, 2) & 1u;
        }

        uint32_t place = 0;
        uint32_t step = 0;
        int32_t *mark = &shown[side * 11u];
        do {
            uint16_t card_id = effect->id;
            *mark = 0;
            int16_t kind = (int16_t)CALL(Card_Kind, (uint32_t)card_id);
            uint32_t offset = step + side * 0xD44u;
            /* Place_Card and Place_Flags: the card word and the flags of PLAYERS[side].places[place] */
            if (((kind != KIND_SEAL_OF_THE_ANCIENTS) || (side != (FIELD(uint8_t, effect, 2) & 1u)))
                && ((*(const uint32_t *)(uintptr_t)(ADDR(Place_Card) + offset) & 0xFFFu) != 0u)
                && ((*(const uint8_t *)(uintptr_t)(ADDR(Place_Flags) + offset) & 2u) == 0u)) {
                *mark = 1;
                CALL(Place_Reveal, side, place, 1u);
                CALL(Event_Post, EVENT_OF(side, EVENT_WAIT), 0x0Fu, 0u, 0u);
            }
            step += 0x90u;
            place++;
            mark++;
        } while (step < 0x5A1u);
        pass++;
    } while (pass < 2u);

    CALL(Event_Post, (((uint32_t)effect->from << 15) & 0xFFFFu) | 0x00F1u, 0x3Cu, 0u, 0u);

    /* this player's side first this time, and from the last place down */
    pass = 0;
    do {
        uint32_t side;
        if (pass == 0) {
            side = FIELD(uint8_t, effect, 2) & 1u;
        } else {
            side = 1u - (FIELD(uint8_t, effect, 2) & 1u);
        }
        int32_t place = 10;
        int32_t *mark = &shown[side * 11u + 10u];
        do {
            if (*mark != 0) {
                CALL(Place_Reveal, side, (uint32_t)place, 0u);
            }
            place--;
            mark--;
        } while (place > -1);
        pass++;
    } while (pass < 2u);

    return 0u;
}
