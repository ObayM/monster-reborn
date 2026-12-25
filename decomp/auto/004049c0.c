#include "../types/std.h"

/* per-frame state machine: builds card/UI data and advances a 7-bit step counter in Command_State */
GAME_FN(0x4049c0, CDECLCALL, void, Command_PutToken, (void)) {
    /* arg 1: the place, face up in bit 8 and defense in bit 9; args 2 and 3: the card */
    uint32_t arg = Event_Arg1;
    uint32_t place = arg & 0xff;
    uint32_t how = (arg >> 8) & 0xff;
    uint32_t defense = (how >> 1) & 1;
    uint32_t face_up = how & 1;
    uint32_t player = (Event_Current & 0xffff) >> 15;

    uint32_t card = ((uint32_t)Event_Arg3 << 16) | (Event_Arg2 & 0xffff);
    uint32_t id = CALL(Card_FromKind, card & 0xfff);
    card = (card & 0xfffff000) | (id & 0xfff);

    uint32_t state = Command_State;
    uint32_t step = state & 0x7f;

    if (step != 0) {
        if (step == 1) {
            Command_State = state ^ (((state + 1) ^ state) & 0x7f);
            return;
        }
        if (step == 2) {
            /* wait until every watcher on the duel screen says it is done */
            uint32_t field = (uint32_t)DuelField_Instance;
            uint32_t entry = FIELD(uint32_t, (void *)field, 0x132c);
            uint32_t end = FIELD(uint32_t, (void *)field, 0x1330);
            if (entry != end) {
                do {
                    void *object = (void *)FIELD(uint32_t, (void *)entry, 4);
                    if ((VCALL(object, 0x4) & 0xff) != 0) return;
                    entry += 0x10;
                } while (entry != FIELD(uint32_t, (void *)field, 0x1330));
            }
            state = Command_State;
            Command_State = state ^ (((state + 1) ^ state) & 0x7f);
            return;
        }
        Command_State = state & ~0x4000u;
        return;
    }

    CALL(Place_PutMonster, player, place, &card, defense, face_up);

    uint32_t spot = (defense & 1) | (face_up * 2);
    spot <<= 13;
    spot |= place & 0x1f;
    spot <<= 1;
    spot |= player & 1;
    uint16_t view = (uint16_t)spot;

    CALL(CardViews_Create, Duel_CardViews, card & 0xfff, &view);

    state = Command_State;
    Command_State = state ^ (((state + 1) ^ state) & 0x7f);
}
