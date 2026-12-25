#include "../cards.h"

GAME_FN(0x5875a0, CDECLCALL, uint16_t, Run_ParasiteParacide, (uint8_t *card))
{
    uint32_t owner = OWNER(card);
    if ((EFFECT_AT(card) & 0x3000) != 0x2000) {
        uint8_t *there = PLACE(owner, EFFECT_AT(card) >> 1 & 0x1f);
        if (ID(there) != EFFECT_ID(card) || !(there[6] & 2)) return 0;
        CALL(Player_AddMark, 1 - owner, EFFECT_ID(card), (FIELD(uint16_t, card, 4) >> 5 & 0xff) << 8 | 0xd);
        CALL(Place_SendToOtherDeckBy, card, OWNER(card), EFFECT_AT(card) >> 1 & 0x1f);
        send_message((1 - OWNER(card)) << 15 | 0x60, 0, 0, 0);
        return 0;
    }
    switch (GAME_VAR(uint8_t, Ask_RunStep)) {
    case 0x80: {
        int32_t i = CALL(Hand_FindSerial, owner, FIELD(uint16_t, card, 4) >> 5 & 0xff);
        if (i < 0) return 0;
        if (CALL(Field_CountFreeZones, OWNER(card)) && CALL(Player_CanSpecialSummon, OWNER(card))) {
            GAME_VAR(uint16_t, Ask_RunStep) = (i & 0xff) << 8 | GAME_VAR(uint8_t, Ask_RunStep);
            return 0x7f;
        }
        CALL(Hand_DestroyCard, OWNER(card), i, Player_Hand + OWNER(card) * SIDE + i * 4, 0);
        return 0;
    }
    case 0x7f: {
        uint8_t place = CALL(Field_FindFreeZone, owner);
        uint32_t i = GAME_VAR(uint8_t, Ask_RunCount), hand = Player_Hand + OWNER(card) * SIDE + i * 4;
        GAME_VAR(uint8_t, Ask_CostStep) = place;
        CALL(Summon_Special, OWNER(card), hand, 1, 1, 1, 0xb, i);
        return 0x7e;
    }
    case 0x7e:
        CALL(Event_AddLink, owner, EFFECT_ID(card), GAME_VAR(uint8_t, Ask_CostStep) << 8 | owner, owner << 8 | 0xd);
        CALL(Player_TakeDamage, OWNER(card), 1000);
    }
    return 0;
}
