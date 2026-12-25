#include "../types/events.h"

/* Runs one ask step of Insect Imitation: pick a monster from the deck and special summon it. */
GAME_FN(0x58f1a0, CDECLCALL, uint16_t, Run_InsectImitation, (Effect *effect))
{
    uint32_t entry;
    uint16_t flags;
    uint32_t step;

    entry = CALL(Table_GetEntry);
    flags = effect->flags;
    entry = (entry & 0xffff0000u) | flags;
    if (entry & 4u)
        return entry & 0xffff0000u;

    step = (uint32_t)Ask_RunStep - 0x7cu;
    if (step > 4u)
        return entry & 0xffff0000u;

    switch (step) {
    case 0: {
        uint32_t from = effect->from;
        uint32_t number = ((from << 15) & 0xffffu) | EVENT_SHUFFLE_DECK;
        CALL(Event_Post, number, 0, 0, 0);
        return 100;
    }
    case 1:
    case 2: {
        uint32_t player = FIELD(uint8_t, effect, 2) & 1u;
        uint32_t card = CALL(Table_GetEntry);
        CALL(Summon_SpecialAsk, player, card, 1, 0, PLACE_DECK, player);
        return 0x7c;
    }
    case 3: {
        uint32_t player = FIELD(uint8_t, effect, 2) & 1u;
        CALL(Selection_Open, player, 6, KIND_INSECT_IMITATION, effect->targets[0]);
        return 0x7e;
    }
    case 4:
        if ((flags & 0xe000u) != 0x2000u)
            return entry & 0xffff0000u;
        uint32_t player = FIELD(uint8_t, effect, 2) & 1u;
        entry = CALL(Player_CanSpecialSummon, player);
        if (entry == 0)
            return 0;
        entry = CALL(Field_CountFreeZones, player);
        if (entry == 0)
            return 0;
        entry = CALL(Selection_Build, player, KIND_INSECT_IMITATION, effect->targets[0]);
        if (entry == 0)
            return 0;
        /* "Please select a monster from the list that you wish to Special-Summon from your deck" */
        CALL(Dialog_SetText, 0x30);
        return 0x7f;
    }
    return entry & 0xffff0000u;
}
