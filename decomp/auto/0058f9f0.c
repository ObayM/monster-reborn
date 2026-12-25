#include "../types/summon.h"

/* Brain Crusher: special summons the monster it names out of a graveyard, face up */
GAME_FN(0x58f9f0, CDECLCALL, uint32_t, Run_BrainCrusher, (Effect *effect)) {
    uint32_t result = CALL(Player_CanSpecialSummon, FIELD(uint8_t, effect, 2) & 1);
    if (result == 0)
        goto done;

    result = CALL(Field_CountFreeZones, FIELD(uint8_t, effect, 2) & 1);
    if (result == 0)
        goto done;

    if (effect->target_count != 1)
        goto done;

    result = CALL(Card_FindLocation, effect->targets[0]);
    if ((result >> 8 & 0xff) != PLACE_GRAVE)
        goto done;

    uint32_t owner = result & 0xff;
    /* the card lies in PLAYERS[owner & 1].grave[result >> 16] */
    uint32_t grave_index = (result >> 16) + (owner & 1) * (sizeof(Player) / 4);
    uint32_t *card = (uint32_t *)(ADDR(Player_Grave) + grave_index * 4u);
    result = CALL(Summon_SpecialAsk, FIELD(uint8_t, effect, 2) & 1, card, 1, HOW_FROM_GRAVE,
                  PLACE_GRAVE, owner);

done:
    return result & 0xffff0000;
}
