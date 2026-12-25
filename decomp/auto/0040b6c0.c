#include "../decomp.h"

/* Advances the low-bit state counter and dispatches an animation/palette update call */
GAME_FN(0x40b6c0, CDECLCALL, uint32_t, Command_TutorialText, (void)) {
    uint32_t flags = Command_State;
    if ((flags & 0x7fu) != 0) {
        uint8_t *base = GAME_VAR(uint8_t *, ADDR(DuelField_Instance));
        uint8_t *obj = *(uint8_t **)(base + 0x133c);
        uint32_t *vtbl = *(uint32_t **)obj;
        uint32_t res = CALL_THIS(vtbl[1], obj);
        if ((uint8_t)res != 0) {
            return res;
        }
        uint32_t cleared = Command_State & ~0x4000u;
        Command_State = cleared;
        return cleared;
    }

    Command_State = flags ^ (((flags + 1u) ^ flags) & 0x7fu);

    uint32_t arg = Event_Arg1;
    uint32_t sel = Event_Arg2 & 0xffffu;
    uint32_t param = Event_Arg3;

    uint32_t table[27];
    table[2] = 0xffffffffu;
    table[5] = 0xffffffffu;
    table[6] = 0x10u;
    table[8] = 0xffffffffu;
    table[9] = 0x10u;
    table[11] = 0xffffffffu;
    table[18] = 0x10u;
    table[21] = 0x10u;
    table[1] = 500u;
    table[7] = 500u;
    table[13] = 500u;
    table[14] = 4u;
    table[19] = 500u;
    table[26] = 4u;
    table[0] = 0x104u;
    table[3] = 0x104u;
    table[4] = 100u;
    table[10] = 100u;
    table[12] = 0x104u;
    table[15] = 0x104u;
    table[16] = 100u;
    table[17] = 5u;
    table[20] = 6u;
    table[22] = 100u;
    table[23] = 7u;
    table[24] = 0x104u;
    table[25] = 100u;

    uint32_t ret = CALL(Dialog_Text, arg);
    uint32_t e = sel * 3u;
    uint32_t last = (param == 0u) ? 1u : 0u;
    uint32_t a4 = table[e + 2u];
    uint8_t *base2 = GAME_VAR(uint8_t *, ADDR(DuelField_Instance));
    uint8_t *obj2 = *(uint8_t **)(base2 + 0x133c);
    uint32_t a2 = table[e + 1u];
    uint32_t a1 = table[e];
    void *thisptr = obj2 + 0x160;

    return CALL(Balloon_Show, thisptr, a1, a2, ret, a4, last);
}
