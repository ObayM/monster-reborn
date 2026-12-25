#include "../types/events.h"
#include "../types/summon.h"

/* one step of a summon where a monster brings itself onto the table by its own effect */
GAME_FN(0x5ad350, THISCALL, uint32_t, Summon_StepItself, (uint32_t self)) {
    switch (SUMMON.step) {
    case 0:
        if (SUMMON.face_up) {
            uint32_t kind = CALL(Card_Kind, (Summon_Target & 0xffff0000) | (uint32_t)Summon_Card);
            CALL(Event_Post, (Summon_Target << 15) | EVENT_SUMMON_VOICE, kind, 0, 5);
        }
        if (SUMMON.tributes & 1) {
            uint32_t number = ((Summon_Target >> 28) << 15) | EVENT_MARK_TRIBUTE;
            CALL(Event_Post, number, SUMMON.tribute1, 0, 0);
        }
        if (SUMMON.tributes & 2) {
            uint32_t number = ((Summon_Target >> 29) << 15) | EVENT_MARK_TRIBUTE;
            CALL(Event_Post, number, SUMMON.tribute2, 0, 0);
        }
        if (SUMMON.tributes & 4) {
            uint32_t number = ((Summon_Target >> 30) << 15) | EVENT_MARK_TRIBUTE;
            CALL(Event_Post, number, SUMMON.tribute3, 0, 0);
        }
        if (SUMMON.tributes & 1)
            CALL(Place_Tribute, SUMMON.tribute_players & 1, SUMMON.tribute1);
        if (SUMMON.tributes & 2)
            CALL(Place_Tribute, (SUMMON.tribute_players >> 1) & 1, SUMMON.tribute2);
        if (SUMMON.tributes & 4)
            CALL(Place_Tribute, (SUMMON.tribute_players >> 2) & 1, SUMMON.tribute3);
        SUMMON.step++;
        return 0;
    case 1: {
        uint32_t position = SUMMON.defense << 8 | SUMMON.face_up;
        uint32_t serial = Card_Serial(Summon_CardCopy);
        uint32_t spot = SUMMON.place << 8 | SUMMON.player;
        CALL(Event_Post, EVENT_SPECIAL_SUMMON, spot, serial, position);
        if (CALL(Card_CanSummonItself, Summon_Card))
            SUMMON.step = 3;
        else
            SUMMON.step = 8;
        return 0;
    }
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
        return CALL(Summon_AskNegate, 0x22);
    case 8: {
        uint32_t card = PLACE_OF(SUMMON.player, SUMMON.place)->card.word;
        if ((card & 0xfff) == 0)
            return 1;
        uint32_t how = (card & 0xffff0000) | (uint32_t)Summon_How;
        CALL(Event_Post, (Summon_Target << 15) | EVENT_MARK_SUMMONED, SUMMON.place, how, 0);
        uint32_t target = Summon_Target;
        if (target & 0x4000) {
            uint32_t where = ((((target >> 15) & 1) << 4) | ((target >> 1) & 0xf)) << 1 | (target & 1);
            uint32_t link = (where << 8) | (self & 0xc0ff);
            uint32_t serial = Card_Serial(PLACE_OF(target & 1, (target >> 1) & 0x1f)->card.word);
            link = (link ^ ((serial ^ (link & 0xff)) & 0xff)) & 0xffff;
            uint16_t kind = (uint16_t)CALL(Card_Kind, Summon_Card);
            if (kind == KIND_COPYCAT || kind == KIND_THE_LAST_WARRIOR_FROM_ANOTHER_PLANET) {
                uint32_t desc = ((Summon_Target & 0x3e) | (Summon_Target << 16) | 0x1c40) << 15;
                CALL(Effect_Queue, desc | (Summon_Card & 0xffff), link & 0xff, link & 0xffff);
            }
        }
        SUMMON.step++;
        return 0;
    }
    default:
        return 1;
    }
}
