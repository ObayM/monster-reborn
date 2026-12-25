#include "../cards.h"
#include "../types/std.h"

/* per-frame tick: periodically calls Reaction_OnCardResult, then polls the objects in the list at +0x132c until one returns nonzero */
GAME_FN(0x407be0, CDECLCALL, void, Command_ReactToCardResult, (void)) {
    if (STEP == 0) {
        uint32_t current_event = Event_Current;
        uint32_t arg1 = GAME_VAR(uint16_t, ADDR(Event_Arg1));
        uint32_t arg3 = GAME_VAR(uint16_t, ADDR(Event_Arg3));
        CALL(Reaction_OnCardResult, (uint16_t)current_event >> 15, arg1, arg3);
        uint32_t state = Command_State;
        state ^= ((state + 1) ^ state) & 0x7f;
        Command_State = state;
    }
    Vector *list = &FIELD(Vector, DuelField_Instance, 0x1328);
    SharedRef *entry = (SharedRef *)list->first;
    if (entry != (SharedRef *)list->last) {
        do {
            void *object = entry->obj;
            if ((VCALL(object, 4) & 0xff) != 0)
                return;
            entry++;
        } while (entry != (SharedRef *)list->last);
    }
    CALL(DuelField_UpdateMusic);
    END_COMMAND();
}
