#include "../cards.h"

/* Parasite Paracide hides in the other player's deck; when it's drawn it summons itself from the hand and bites */
GAME_FN(0x5875a0, CDECLCALL, uint16_t, Run_ParasiteParacide, (Effect *effect)) {
    uint32_t owner = effect->player;
    if (effect->part != 2) {
        Place *here = PLACE_OF(owner, effect->place);
        if (here->card.id != effect->id || !here->face_up) return 0;
        CALL(Player_AddMark, 1 - owner, effect->id, (effect->flags >> 5 & 0xff) << 8 | LINK_CONTROL_MARK);
        CALL(Place_SendToOtherDeckBy, effect, effect->player, effect->place);
        send_message((1 - effect->player) << 15 | EVENT_SHUFFLE_DECK, 0, 0, 0);
        return 0;
    }
    switch (Ask_RunStep) {
    case 0x80: {
        int32_t index = CALL(Hand_FindSerial, owner, effect->flags >> 5 & 0xff);
        if (index < 0) return 0;
        if (CALL(Field_CountFreeZones, effect->player) && CALL(Player_CanSpecialSummon, effect->player)) {
            GAME_VAR(uint16_t, ADDR(Ask_RunStep)) = (index & 0xff) << 8 | Ask_RunStep;
            return 0x7f;
        }
        CALL(Hand_DestroyCard, effect->player, index, &PLAYER_OF(effect->player)->hand[index], 0);
        return 0;
    }
    case 0x7f: {
        uint8_t place = CALL(Field_FindFreeZone, owner);
        uint32_t index = Ask_RunCount;
        Card *hand_card = &PLAYER_OF(effect->player)->hand[index];
        GAME_VAR(uint8_t, ADDR(Ask_CostStep)) = place;
        CALL(Summon_Special, effect->player, hand_card, 1, 1, 1, PLACE_HAND, index);
        return 0x7e;
    }
    case 0x7e:
        CALL(Event_AddLink, owner, effect->id, GAME_VAR(uint8_t, ADDR(Ask_CostStep)) << 8 | owner, owner << 8 | LINK_CONTROL_MARK);
        CALL(Player_TakeDamage, effect->player, 1000);
    }
    return 0;
}
