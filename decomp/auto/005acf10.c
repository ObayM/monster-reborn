#include "../types/events.h"
#include "../types/summon.h"

/* carries a special summon that is already running one step further */
GAME_FN(0x5acf10, THISCALL, uint32_t, Summon_StepSpecial, (uint32_t self))
{
    switch ((Summon_State >> 5) & 0x7f) {        /* the step the summon is at */
    case 0:
        /* the step goes to 2 */
        Summon_State = (Summon_State & 0xf01f) | (2 << 5);
        /* fall through */
    case 2:
        if (SUMMON.face_up) {
            uint32_t target = SUMMON.target;
            uint32_t kind = CALL(Card_Kind, (target & 0xffff0000) | SUMMON.card);
            CALL(Event_Post, (SUMMON.target << 15) | EVENT_SUMMON_VOICE, kind, 0, HOW_SPECIAL);
        }
        break;
    case 3: {
        uint32_t kind = CALL(Card_Kind, SUMMON.card);
        if ((kind & 0xffff) >= KIND_INSECT_MONSTER_TOKEN) {
            kind = CALL(Card_Kind, SUMMON.card);
            if ((kind & 0xffff) <= KIND_SLIME_TOKEN) {
                uint32_t copy = SUMMON.copy.word;
                uint32_t spot = SUMMON.face_up | (SUMMON.defense << 1) | ((SUMMON.place & 0xf) << 4);
                CALL(Event_Post, (SUMMON.target << 15) | EVENT_PUT_SPECIAL_SUMMON, spot << 8,
                     (kind & 0xffff0000) | (copy & 0xffff), copy >> 16);
                break;
            }
        }
        uint32_t copy = SUMMON.copy.word;
        CALL(Event_Post, EVENT_SPECIAL_SUMMON, TABLE_SPOT(SUMMON.player, SUMMON.place), Card_Serial(copy),
             (SUMMON.defense << 8) | SUMMON.face_up);
        break;
    }
    case 4: {
        Place *place = PLACE_OF(SUMMON.player, SUMMON.place);
        if (place->card.id == 0)
            return 1;
        CALL(Event_Post, (SUMMON.target << 15) | EVENT_MARK_SUMMONED, SUMMON.place,
             (place->card.word & 0xffff0000) | SUMMON.how, 0);
        if (!SUMMON.face_up)
            break;
        uint32_t spot = (SUMMON.defense << 5) | ((SUMMON.place & 0xf) << 1) | SUMMON.player;
        uint32_t from = ((spot << 8) | (self & 0xc0ff)) & 0xffff;
        from = (from & 0xff00) | (Card_Serial(PLACE_OF(SUMMON.player, SUMMON.place)->card.word) & 0xff);
        uint32_t kind = CALL(Card_Kind, SUMMON.card) & 0xffff;
        if (kind == KIND_COPYCAT || kind == KIND_THE_LAST_WARRIOR_FROM_ANOTHER_PLANET) {
            uint32_t target = SUMMON.target;
            CALL(Effect_Queue, (((target & 0x3e) | (target << 16) | 0x1c40) << 15) | SUMMON.card,
                 from & 0xff, from);
        }
        break;
    }
    default:
        return 1;
    }
    /* on to the next step */
    Summon_State = (Summon_State & 0xf01f) | ((Summon_State + 0x20) & 0xfe0);
    return 0;
}
