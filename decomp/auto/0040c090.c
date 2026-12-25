#include "../types/duel.h"

/* opens a selection: the first step sets it up, later ones ask the field whether the pick is done and store the answer */
GAME_FN(0x40c090, CDECLCALL, uint32_t, Command_OpenSelection, (void)) {
    uint32_t current = Event_Current;
    uint32_t state = Command_State;
    uint32_t extra = Event_Arg2;
    uint32_t player = (current & 0xffff) >> 15;
    uint32_t kind = (current >> 16) & 0xffff;
    uint32_t count = extra & 0xffff;
    uint32_t picks = (extra >> 16) & 0xffff;

    if ((state & 0x7f) != 0) {
        uint32_t self = (uint32_t)DuelField_Instance;
        uint32_t listener = FIELD(uint32_t, self, 0x1308);
        uint32_t result = self;
        if (listener != 0) {
            result = CALL_FAST(FIELD(uint32_t, FIELD(uint32_t, listener, 0), 4), listener, state);
            if ((result & 0xff) != 0)
                return result;
            state = Command_State;
        }
        state &= ~0x4000u;
        Dialog_Answer = Selection_Picked;
        Command_State = state;
        return result;
    }

    state ^= ((state + 1) ^ state) & 0x7f;
    Command_State = state;
    if (picks == 0)
        picks = kind != KIND_BIG_EYE ? 6 : 11;
    return CALL(Selection_Open, player, picks, kind, count);
}
