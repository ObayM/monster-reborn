#include "../types/events.h"

static inline uint32_t Insect_Player(const Effect *effect) { return FIELD(uint8_t, effect, 2) & 1; }

/* Runs one ask step of Insect Imitation: pick a monster from the deck and special summon it. */
GAME_FN(0x58f1a0, CDECLCALL, uint16_t, Run_InsectImitation, (Effect *effect))
{
    CALL(Table_GetEntry);
    if (effect->negated)
        return 0;

    uint32_t step = Ask_RunStep - 0x7c;
    if (step > 4)
        return 0;

    switch (step) {
    case 0: {
        CALL(Event_Post, EVENT_OF(effect->player, EVENT_SHUFFLE_DECK), 0, 0, 0);
        return 100;
    }
    case 1:
    case 2: {
        uint32_t player = Insect_Player(effect);
        uint32_t card = CALL(Table_GetEntry);
        CALL(Summon_SpecialAsk, player, card, 1, 0, PLACE_DECK, player);
        return 0x7c;
    }
    case 3: {
        CALL(Selection_Open, Insect_Player(effect), 6, KIND_INSECT_IMITATION, effect->targets[0]);
        return 0x7e;
    }
    case 4:
        if (effect->target_count != 1)
            return 0;
        uint32_t player = Insect_Player(effect);
        if (CALL(Player_CanSpecialSummon, player) == 0)
            return 0;
        if (CALL(Field_CountFreeZones, player) == 0)
            return 0;
        if (CALL(Selection_Build, player, KIND_INSECT_IMITATION, effect->targets[0]) == 0)
            return 0;
        /* "Please select a monster from the list that you wish to Special-Summon from your deck" */
        CALL(Dialog_SetText, 0x30);
        return 0x7f;
    }
    return 0;
}
