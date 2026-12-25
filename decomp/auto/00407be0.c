#include "../decomp.h"

/* per-frame tick: periodically calls Reaction_OnCardResult, then polls the objects in the list at +0x132c until one returns nonzero */
GAME_FN(0x407be0, CDECLCALL, void, Command_ReactToCardResult, (void)) {
    if ((GAME_VAR(uint8_t, ADDR(Command_State)) & 0x7f) == 0) {
        uint32_t current_event = Event_Current;
        uint32_t arg1 = Event_Arg1;
        uint32_t arg3 = Event_Arg3;
        CALL(Reaction_OnCardResult, (current_event & 0xffff) >> 15, arg1, arg3);
        uint32_t state = Command_State;
        state ^= ((state + 1) ^ state) & 0x7f;
        Command_State = state;
    }
    uint32_t field = (uint32_t)DuelField_Instance;
    uint32_t entry = FIELD(uint32_t, field, 0x132c);
    uint32_t end_address = field + 0x1330;
    uint32_t end = FIELD(uint32_t, field, 0x1330);
    if (entry != end) {
        do {
            uint32_t object = FIELD(uint32_t, entry, 4);
            uint32_t vtable = FIELD(uint32_t, object, 0);
            uint32_t result = CALL_THIS(FIELD(uint32_t, vtable, 4), object);
            if ((result & 0xff) != 0) {
                return;
            }
            end = FIELD(uint32_t, end_address, 0);
            entry += 0x10;
        } while (entry != end);
    }
    CALL(DuelField_UpdateMusic);
    Command_State = Command_State & 0xffffbfff;
}
