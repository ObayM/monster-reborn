#include "../decomp.h"

/* builds a shared reference to a newly created object, appends it to a list,
   then checks list entries until one of their virtual checks returns true */
GAME_FN(0x40a7c0, CDECLCALL, void, sub_40a7c0, (void)) {
    uint8_t *F = (uint8_t *)guest_frame();
    uint8_t *color = F + 8;
    uint8_t *ref = F + 0x0c;

    uint32_t flag_a2 = (GAME_VAR(uint16_t, Event_Arg1) == 0) ? 1u : 0u;
    uint32_t flag_a4 = (GAME_VAR(uint16_t, Event_Arg2) == 0) ? 1u : 0u;
    uint32_t g = GAME_VAR(uint32_t, Command_State);

    if ((g & 0x7f) == 0) {
        uint32_t tmp = (g + 1) ^ g;
        tmp &= 0x7f;
        uint32_t newg = g ^ tmp;
        GAME_VAR(uint32_t, Command_State) = newg;

        uint32_t v = (uint32_t)GAME_VAR(uint8_t, Event_Arg3) & 0x1f;
        v |= 0xc000;
        v <<= 1;
        v |= (uint32_t)(GAME_VAR(uint16_t, Event_Current) >> 15);
        *(uint16_t *)color = (uint16_t)v;

        uint32_t res;
        uint32_t alloc = CALL(new_54a1d0, 0x134);
        if (alloc != 0) {
            res = CALL(sub_4571d0, alloc, (uint32_t)color, flag_a4, flag_a2, 1u);
        } else {
            res = 0;
        }

        uint32_t base = GAME_VAR(uint32_t, 0x5f3280);
        uint32_t vec = base + 0x1328;

        *(uint32_t *)(ref + 4) = 0;
        *(uint32_t *)(ref + 0) = 0x5da438;
        *(uint32_t *)(ref + 0xc) = 0;
        *(uint32_t *)(ref + 0x8) = 0;
        CALL_THIS(GAME_VAR(uint32_t, 0x5da43c), (uint32_t)ref);

        if (res != 0) {
            *(uint32_t *)(ref + 4) = res;
            *(uint32_t *)(ref + 0xc) = (uint32_t)ref;
            *(uint32_t *)(ref + 0x8) = (uint32_t)ref;
        }

        uint32_t pos = *(uint32_t *)(vec + 8);
        CALL(Vec16_Insert_40c3e0, vec, pos, (uint32_t)ref);

        *(uint32_t *)(ref + 0) = 0x5da438;
        CALL(SharedRef_Release, (uint32_t)ref);
    }

    uint32_t base2 = GAME_VAR(uint32_t, 0x5f3280);
    uint32_t cur = *(uint32_t *)(base2 + 0x132c);
    if (cur != *(uint32_t *)(base2 + 0x1330)) {
        do {
            uint32_t o = *(uint32_t *)(cur + 4);
            uint32_t vt = *(uint32_t *)o;
            uint32_t r = CALL_THIS(*(uint32_t *)(vt + 4), o);
            if ((r & 0xff) != 0) {
                return;
            }
            cur += 0x10;
        } while (cur != *(uint32_t *)(base2 + 0x1330));
    }

    uint32_t g2 = GAME_VAR(uint32_t, Command_State);
    g2 &= ~0x4000u;
    GAME_VAR(uint32_t, Command_State) = g2;
}
