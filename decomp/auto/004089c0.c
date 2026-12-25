#include "../cards.h"
#include "../types/std.h"

/* plays the reaction line of the command's player, then polls the queued objects of the duel
 * screen until none is busy any more, and ends the command */
GAME_FN(0x4089c0, CDECLCALL, uint32_t, Command_PlayReaction, (void))
{
    if (STEP == 0) {
        uint32_t player = (Event_Current >> 15) & 1;
        CALL(Reaction_PlayLine02, player);
        NEXT_STEP();
        return Command_State;
    }

    uint32_t screen = (uint32_t)DuelField_Instance;
    SharedRef *ref = FIELD(SharedRef *, screen, 0x132c);
    if (ref != FIELD(SharedRef *, screen, 0x1330)) {
        do {
            void *obj = ref->obj;
            uint32_t busy = VCALL(obj, 4);
            if ((uint8_t)busy != 0)
                return busy;
            ref++;
        } while (ref != FIELD(SharedRef *, screen, 0x1330));
    }

    END_COMMAND();
    return Command_State;
}
