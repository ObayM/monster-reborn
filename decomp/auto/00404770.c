#include "../cards.h"
#include "../types/std.h"

/* step 0: post the duel's result as a DuelEndEffect on the field screen's list, then wait in later
 * steps until every effect there reports it is done */
GAME_FN(0x404770, CDECLCALL, void, Command_EndDuel, (void)) {
    if (STEP == 0) {
        uint16_t result = Event_Arg1;
        if (result < 3) {
            int32_t shown = result;
            uint8_t other = ~Duel_Seats & 1;        /* the player not on this screen */
            uint32_t event_player = EVENTS.current.player;
            if (event_player == other) {
                if (shown < 2) shown = (shown == 0);
                else shown = 2;
            }
            uint32_t object = CALL(Mem_Alloc, 0xa8);
            if (object) object = CALL(DuelEndEffect_Construct, object, (uint32_t)shown, 0);
            Vector *list = (Vector *)((uint8_t *)DuelField_Instance + 0x1328);
            SharedRef ref;
            ref.prev = NULL;
            ref.vtbl = ADDR(EffectRef_Vtable);
            ref.next = NULL;
            ref.obj = NULL;
            CALL_THIS(GAME_VAR(uint32_t, ADDR(EffectRef_Vtable) + 0x4), &ref);
            if (object) {
                ref.obj = (void *)object;
                ref.prev = &ref;
                ref.next = &ref;
            }
            CALL(Vector_InsertEffectRef, list, list->last, &ref);
            ref.vtbl = ADDR(EffectRef_Vtable);
            CALL(SharedRef_Release, &ref);
        }
        NEXT_STEP();
        return;
    }
    Vector *list = (Vector *)((uint8_t *)DuelField_Instance + 0x1328);
    for (SharedRef *entry = (SharedRef *)list->first; entry != (SharedRef *)list->last; entry++) {
        void *effect = entry->obj;
        uint32_t busy = CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, effect, 0), 4), effect);
        if (busy & 0xff) return;
    }
    END_COMMAND();
}
