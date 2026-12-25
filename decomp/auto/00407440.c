#include "../decomp.h"

/* runs the duel screen's reaction to a changed card once, then waits while any of its dialogs is busy with it */
GAME_FN(0x407440, CDECLCALL, void, Command_ReactToCardChange, (void)) {
    uint32_t current = Event_Current;
    uint32_t player = (current & 0xffff) >> 15;
    uint32_t id = CALL(Card_FromKind, current >> 16) & 0xffff;
    uint32_t place = Event_Arg2 & 0xffff;
    uint8_t state = Command_State;

    if ((state & 0x7f) == 0) {
        uint32_t kind = CALL(Card_Kind, id) & 0xffff;
        CALL(Reaction_OnCardChanged, player, kind, place);
        uint32_t next = Command_State;
        Command_State = next ^ (((next + 1) ^ next) & 0x7f);
    }

    uint32_t duel_field = (uint32_t)DuelField_Instance;
    uint32_t node = FIELD(uint32_t, (void *)duel_field, 0x132c);
    if (node != FIELD(uint32_t, (void *)duel_field, 0x1330)) {
        do {
            uint32_t dialog = FIELD(uint32_t, (void *)node, 4);
            uint32_t vtbl = FIELD(uint32_t, (void *)dialog, 0);
            uint8_t busy = (uint8_t)CALL_THIS(FIELD(uint32_t, (void *)vtbl, 4), (void *)dialog);
            if (busy != 0)
                return;
            node += 0x10;
        } while (node != FIELD(uint32_t, (void *)duel_field, 0x1330));
    }

    Command_State &= 0xffffbfff;
}
