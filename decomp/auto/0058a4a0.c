#include "../types/chain.h"
#include "../types/summon.h"

/* Call Of The Haunted and Premature Burial: special summon the monster this effect names from its
 * owner's graveyard, then tie the card to the summoned monster for as long as it stays out */
GAME_FN(0x58a4a0, CDECLCALL, uint16_t, Run_ReviveWithLink, (Effect *effect)) {
    uint32_t from = effect->from;
    uint32_t player = from & 1;
    uint32_t place = (from >> 1) & 0x1f;
    /* the card lying in that place, PLACE_OF(player, place)->card.word */
    uint32_t table_card = *(const uint32_t *)(ADDR(Place_Card) + place * 0x90 + player * 0xd44);

    if ((table_card & 0xfff) != effect->id)
        return 0;

    switch (CHAIN_STATE.run_step) {
    case 0x64:
        CALL(Trigger_Release);
        return 0;
    case 0x7f: {
        uint16_t kind = (uint16_t)CALL(Card_Kind, effect->id);
        if (kind == KIND_CALL_OF_THE_HAUNTED) {
            uint32_t from = effect->from;
            uint32_t player = from & 1;
            uint32_t summon_spot = TABLE_SPOT(player, SUMMON.place);
            uint32_t card_spot = TABLE_SPOT(player, (from >> 1) & 0x1f);
            CALL(Event_AddLink, player, card_spot, summon_spot, LINK_WHILE_OUT);
        } else if (kind == KIND_PREMATURE_BURIAL) {
            uint32_t from = effect->from;
            uint32_t player = from & 1;
            uint32_t summon_spot = TABLE_SPOT(player, SUMMON.place);
            uint32_t card_spot = TABLE_SPOT(player, (from >> 1) & 0x1f);
            CALL(Place_LinkEquip, player, card_spot, summon_spot);
        }
        return 100;
    }
    case 0x80: {
        uint32_t card = ((uint32_t)effect->targets[1] << 16) | effect->targets[0];
        uint16_t effect_flags = effect->flags;
        uint32_t *slot = (uint32_t *)((uint8_t *)guest_frame() + 0xc);
        *slot = card;
        /* not negated, and the one target card is named */
        if ((effect_flags & 4) == 0 && (effect_flags & 0xe000) == 0x4000) {
            if (CALL(Grave_FindCard, player, (uint32_t)slot) != 0) {
                if (CALL(Field_CountFreeZones, effect->from & 1) != 0) {
                    if (CALL(Player_CanSpecialSummon, effect->from & 1) != 0) {
                        CALL(Trigger_Hold);
                        player = effect->from & 1;
                        CALL(Summon_Special, player, (uint32_t)slot, 1, 0, HOW_FROM_GRAVE, 0xe, player);
                        return 0x7f;
                    }
                }
            }
        }
        if ((uint16_t)CALL(Card_SpellIcon, effect->id) == 3)
            FIELD(uint8_t, effect, 4) |= 8;     /* to_grave: it goes to the graveyard after all */
        return 0;
    }
    }
    return 0;
}
