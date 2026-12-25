#include "../decomp.h"

/* per-frame tick: periodically calls Reaction_OnCardResult, then polls the objects in the list at +0x132c until one returns nonzero */
GAME_FN(0x407be0, CDECLCALL, void, Command_ReactToCardResult, (void)) {
    if ((GAME_VAR(uint8_t, ADDR(Command_State)) & 0x7f) == 0) {
        uint32_t a = Event_Current;
        uint32_t c = Event_Arg1;
        uint32_t e = Event_Arg3;
        CALL(Reaction_OnCardResult, (a & 0xffff) >> 15, c, e);
        uint32_t v = Command_State;
        v ^= ((v + 1) ^ v) & 0x7f;
        Command_State = v;
    }
    uint32_t g = (uint32_t)DuelField_Instance;
    uint32_t it = FIELD(uint32_t, g, 0x132c);
    uint32_t endp = g + 0x1330;
    uint32_t end = FIELD(uint32_t, g, 0x1330);
    if (it != end) {
        do {
            uint32_t obj = FIELD(uint32_t, it, 4);
            uint32_t vt = FIELD(uint32_t, obj, 0);
            uint32_t r = CALL_THIS(FIELD(uint32_t, vt, 4), obj);
            if ((r & 0xff) != 0) {
                return;
            }
            end = FIELD(uint32_t, endp, 0);
            it += 0x10;
        } while (it != end);
    }
    CALL(DuelField_UpdateMusic);
    Command_State = Command_State & 0xffffbfff;
}
