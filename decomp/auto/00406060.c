#include "../cards.h"
#include "../types/std.h"

/* the listeners of the duel screen (open dialogs and the like) that have to agree before a command goes on */
typedef struct ListenerRefs {
    SharedRef *first;   /* 0x132c in DuelField */
    SharedRef *last;    /* 0x1330 */
} ListenerRefs;

/* EVENT_SHUFFLE_HAND: wait until every listener agrees, shuffle the hand with the given seed and send its
   card views to their new places; when the views have stopped moving, the command is done */
GAME_FN(0x406060, CDECLCALL, void, Command_ShuffleHand, (void)) {
    uint32_t current = Event_Current;
    uint32_t arg2 = Event_Arg2;
    uint32_t player = (current & 0xffff) >> 15;
    uint32_t seed = (arg2 & 0xffff) << 16 | current >> 16;

    if (STEP == 0) {
        ListenerRefs *refs = &FIELD(ListenerRefs, DuelField_Instance, 0x132c);
        for (SharedRef *ref = refs->first; ref != refs->last; ref++) {
            if ((VCALL(ref->obj, 4) & 0xff) != 0)
                return;
        }
        CALL(Rand_SetSeed, seed);
        if (CALL(Hand_Shuffle, player) != 0) {
            for (uint32_t i = 0; i < PLAYER_OF(player)->hand_count; i++) {
                uint32_t view = CALL(CardViews_Get, player, PLACE_HAND, i);
                if (view != 0) {
                    FIELD(uint32_t, view, 0x18) = 5;
                    FIELD(uint32_t, view, 0x1c) = 0x200;
                }
            }
        }
        PLACE_OF(player, PLACE_ITSELF)->state &= ~(1u << PLAYER_FLAG_SHUFFLE_HAND);
        NEXT_STEP();
    } else if (STEP == 1) {
        if ((CALL(CardViews_AnyMoving, Duel_CardViews) & 0xff) == 0)
            END_COMMAND();
    }
}
