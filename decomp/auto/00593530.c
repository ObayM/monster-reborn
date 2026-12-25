#include "../types/events.h"

/* Picks a card of a graveyard as the effect's target: the computer at once, a player in three steps */
GAME_FN(0x593530, CDECLCALL, uint32_t, Ask_GraveCard, (Effect *effect)) {
    uint32_t seats = Duel_Seats;
    uint32_t computer = (seats >> 1) & 3;
    uint32_t from = effect->from;
    if ((computer >> (from & 1)) & 1) {
        uint32_t id = effect->id;
        effect->target_count = 0;
        int32_t pick = (int32_t)CALL(Cpu_PickCard, from & 1, id, 0);
        if (pick >= 0) {
            uint32_t *chosen = (uint32_t *)ADDR(Selection_Cards) + pick;
            uint32_t word = *chosen;
            uint32_t owner = (word >> 12) & 1;
            uint32_t event = owner ? 0x8000 : 0;
            uint32_t serial = Card_Serial(word);
            uint32_t kind = CALL(Card_Kind, *(uint16_t *)chosen & 0xfff, serial, 0);
            CALL(Event_Post, event | EVENT_SHOW_GRAVE_CARD, kind, serial, 0);
            event |= EVENT_LOOK_AT_CARD;
            CALL(Event_Post, event, owner, PLACE_GRAVE, 0);
            CALL(Effect_PushTarget, effect, *(uint16_t *)chosen);
            CALL(Effect_PushTarget, effect, *chosen >> 16);
        }
        return 1;
    }

    uint32_t step = Ask_TargetStep;
    if (step == 0) {
        uint32_t id = effect->id;
        effect->target_count = 0;
        uint32_t kind = CALL(Card_Kind, id);
        if (CALL(Selection_Build, (uint32_t)effect->from & 1, kind, 0) == 0)
            return 1;
        CALL(Dialog_SetText, 0x5e);
    } else if (step == 1) {
        uint32_t kind = CALL(Card_Kind, effect->id);
        CALL(Selection_Open, (uint32_t)effect->from & 1, 6, kind & 0xffff, 0);
    } else {
        uint32_t copy = ((Card *)CALL(Table_GetEntry))->copy;
        uint32_t serial = ((Card *)CALL(Table_GetEntry))->owner + copy * 2;
        uint32_t kind = CALL(Card_Kind, *(uint16_t *)CALL(Table_GetEntry) & 0xfff);
        uint32_t word = *(uint32_t *)CALL(Table_GetEntry);
        CALL(Event_Post, (word >> 12) << 15 | EVENT_SHOW_GRAVE_CARD, kind, serial, 0);
        uint32_t entry = CALL(Table_GetEntry);
        uint32_t owner = ((Card *)entry)->owner;
        CALL(Event_Post, (entry & 0xffff0000u) | (((uint32_t)effect->from << 15) & 0x8000) | EVENT_LOOK_AT_CARD,
             owner, PLACE_GRAVE, 0);
        uint32_t *target = (uint32_t *)CALL(Table_GetEntry);
        CALL(Effect_PushTarget, effect, *(uint16_t *)target);
        CALL(Effect_PushTarget, effect, *target >> 16);
        return 1;
    }

    uint32_t asked = Ask_TargetStep;
    GAME_VAR(uint16_t, ADDR(Ask_TargetStep)) ^= (uint16_t)((((asked + 1) & 0xff) ^ asked) & 0xff);
    return 0;
}
