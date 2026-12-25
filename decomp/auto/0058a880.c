#include "../cards.h"

#define SIDE_BIT(side) ((side) ? 0x8000 : 0)
#define WAIT Ask_CostStep
#define ASKING GAME_VAR(uint16_t, ADDR(Ask_RunStep))    /* the step, and the player in the upper half */

/* Cyber Jar: destroy all monsters, then each player draws five cards and may summon them. */
GAME_FN(0x58a880, CDECLCALL, uint16_t, Run_CyberJar, (uint8_t *effect))
{
    if (effect[4] & 4) return 0;
    uint32_t side = ASKING >> 8, id, owner;
    switch (ASKING & 0xff) {
    case 0x80:
        CALL(Field_DestroyBy, effect, 0x1f001f);
        if ((EFFECT_AT(effect) & 0xfc0) == 0x500) {
            CALL(Fighter_DestroyBy, effect, 0);
            CALL(Fighter_DestroyBy, effect, 1);
        }
        return 0x7f;
    case 0x7f:
        side = TURN_OF;
        uint16_t wait = (WAIT & 0xff00) | 5;
        ASKING = side << 8 | (ASKING & 0xff);
        WAIT = wait;
        FIELD(uint16_t, effect, 8) = 0;
        FIELD(uint16_t, effect, 6) = 0;
        FIELD(uint16_t, effect, 10) = CALL(Player_CanSpecialSummon, 0);
        FIELD(uint16_t, effect, 12) = CALL(Player_CanSpecialSummon, 1, 0);
        CALL(Event_Post, SIDE_BIT(ASKING & 0xff00) | 0xf1, 0x1e, 0, 0, 1, 0);
        CALL(Trigger_Hold);
        return 0x7e;
    case 0x7e: {
        if (!(COUNT(side, 4) & 0xff00)) return 0x7a;
        uint32_t *card = (uint32_t *)(ADDR(Player_Deck) + (side & 1) * SIDE);
        id = *card & 0xfff, owner = *card >> 12 & 1;
        CALL(Event_ShowFlip, side, id);
        if (!CALL(Hand_IsParasite, side, card, side, id)) {
            uint32_t kind = CALL(Card_Kind, id, 0xd, 0);
            CALL(Event_Post, SIDE_BIT(side) | 0x20, kind, 0xd, 0);
        }
        CALL(Event_Post, SIDE_BIT(side) | 0xf1, 0x1e, 0, 0);
        if (!CALL(Card_IsMonster, id, SIDE_BIT(side) | 0xf1, 0x1e, 0, 0) || (uint16_t)CALL(Card_Level, id) >= 5
            || CALL(Card_IsSpecialSummonOnly, id))
            return 0x7c;
        if ((int)CALL(Field_CountFreeZones, owner) > 0 && FIELD(uint16_t, effect, 10 + owner * 2)) {
            CALL(Card_Copy, ADDR(Run_Card), card);
            return 0x7d;
        }
        CALL(Deck_DiscardTop, side, 1, 0);
        return 0x7a;
    }
    case 0x7d:
        owner = GAME_VAR(uint32_t, ADDR(Run_Card)) >> 12 & 1;
        CALL(Summon_SpecialAsk, owner, ADDR(Run_Card), 0, 0, 0xd, side);
        FIELD(uint16_t, effect, 6 + owner * 2) |=
            1 << (CALL(Field_FindFreeZone, owner, owner, ADDR(Run_Card), 0, 0, 0xd, side) & 31);
        return 0x7a;
    case 0x7c:
        CALL(Event_Post, SIDE_BIT(side) | 0x61, 1, 1, 0);
        return 0x7a;
    case 0x7a:
        WAIT = (WAIT & 0xff00) | ((WAIT - 1) & 0xff);
        if (WAIT & 0xff) return 0x7e;
        WAIT = (WAIT & 0xff00) | 5;
        ASKING = ((1 - side) & 0xff) << 8 | (ASKING & 0xff);
        return (uint8_t)(ASKING >> 8) != TURN_OF ? 0x7e : 0x78;
    case 0x78:
        for (int i = 0; i < 2; i++) {
            side = TURN_OF ^ i;
            CALL(Field_ShuffleSetMonsters, side, FIELD(uint16_t, effect, 6 + side * 2));
        }
        for (int i = 0; i < 2; i++)
            CALL(Hand_PostShuffle, TURN_OF ^ i);
        CALL(Trigger_Release);
    }
    return 0;
}
