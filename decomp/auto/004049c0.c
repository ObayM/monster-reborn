#include "../decomp.h"

/* per-frame state machine: builds card/UI data and advances a 7-bit step counter in Command_State */
GAME_FN(0x4049c0, CDECLCALL, void, sub_4049c0, (void)) {
    uint32_t w_a2 = GAME_VAR(uint16_t, Event_Arg1);
    uint32_t local_4 = w_a2 & 0xff;
    uint32_t b3 = (w_a2 >> 8) & 0xff;
    uint32_t local_8 = (b3 >> 1) & 1;
    uint32_t uVar6 = b3 & 1;

    uint32_t side = (GAME_VAR(uint32_t, Event_Current) & 0xffff) >> 15;

    uint32_t local_c = ((uint32_t)GAME_VAR(uint16_t, Event_Arg3) << 16) |
                       (GAME_VAR(uint32_t, Event_Arg2) & 0xffff);

    uint32_t id = CALL(Card_FromKind, local_c & 0xfff);
    local_c = (local_c & 0xfffff000) | (id & 0xfff);

    uint32_t stateword = GAME_VAR(uint32_t, Command_State);
    uint32_t st = stateword & 0x7f;

    if (st != 0) {
        if (st == 1) {
            uint32_t d = ((stateword + 1) ^ stateword) & 0x7f;
            GAME_VAR(uint32_t, Command_State) = stateword ^ d;
            return;
        }
        if (st == 2) {
            uint32_t base = GAME_VAR(uint32_t, 0x5f3280);
            uint32_t itr = FIELD(uint32_t, (void *)base, 0x132c);
            uint32_t end = FIELD(uint32_t, (void *)base, 0x1330);
            if (itr != end) {
                do {
                    uint32_t obj = FIELD(uint32_t, (void *)itr, 4);
                    uint32_t vtbl = *(uint32_t *)obj;
                    uint32_t r = CALL_THIS(*(uint32_t *)(vtbl + 4), obj);
                    if ((r & 0xff) != 0) {
                        return;
                    }
                    itr += 0x10;
                } while (itr != FIELD(uint32_t, (void *)base, 0x1330));
            }
            uint32_t v = GAME_VAR(uint32_t, Command_State);
            uint32_t d = ((v + 1) ^ v) & 0x7f;
            GAME_VAR(uint32_t, Command_State) = v ^ d;
            return;
        }
        GAME_VAR(uint32_t, Command_State) = stateword & 0xffffbfff;
        return;
    }

    CALL(Place_PutMonster, side, local_4, &local_c, local_8, uVar6);

    uint32_t eax = (local_8 & 1) | (uVar6 * 2);
    eax <<= 13;
    eax |= local_4 & 0x1f;
    eax <<= 1;
    eax |= side & 1;
    uint16_t local_e = (uint16_t)eax;

    CALL(sub_41d160, GAME_VAR(uint32_t, 0x5f300c), local_c & 0xfff, &local_e);

    uint32_t v = GAME_VAR(uint32_t, Command_State);
    uint32_t d = ((v + 1) ^ v) & 0x7f;
    GAME_VAR(uint32_t, Command_State) = v ^ d;
}
