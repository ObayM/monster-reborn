#include "../cards.h"
#include "../types/std.h"

/* EVENT_SHUFFLE_HAND: wait until every listener agrees, shuffle the hand with the given seed and send its
   card views to their new places; when the views have stopped moving, the command is done */
GAME_FN(0x406060, CDECLCALL, void, Command_ShuffleHand, (void)) {
    uint32_t current = GAME_VAR(uint32_t, ADDR(Event_Current));
    uint32_t arg2 = GAME_VAR(uint32_t, ADDR(Event_Arg2));
    uint32_t player = (current & 0xffff) >> 15;
    uint32_t seed = (arg2 & 0xffff) << 16 | current >> 16;

    if (STEP == 0) {
        uint8_t *field = (uint8_t *)DuelField_Instance;
        SharedRef *ref = *(SharedRef **)(field + 0x132c);
        SharedRef *end = *(SharedRef **)(field + 0x1330);
        while (ref != end) {
            if ((VCALL(ref->obj, 4) & 0xff) != 0)
                return;
            end = *(SharedRef **)(field + 0x1330);
            ref++;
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
        GAME_VAR(uint32_t, ADDR(Player_State) + player * 0xd44) &= ~0x10u;   /* PLAYER_FLAG_SHUFFLE_HAND */
        NEXT_STEP();
    } else if (STEP == 1) {
        if ((CALL(CardViews_AnyMoving, Duel_CardViews) & 0xff) == 0)
            END_COMMAND();
    }
}
