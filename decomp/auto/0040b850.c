#include "../decomp.h"

/* advances a 7-bit frame counter and feeds either display-restraint or centered geometry to the renderer sub-object */
GAME_FN(0x40b850, CDECLCALL, void, sub_40b850, (void)) {
    uint32_t flags = GAME_VAR(uint32_t, Command_State);
    if (flags & 0x7f) {
        uint32_t obj = *(uint32_t *)(GAME_VAR(uint32_t, 0x5f3280) + 0x133c);
        uint32_t vtbl = *(uint32_t *)obj;
        uint32_t r = CALL_THIS(*(uint32_t *)(vtbl + 4), obj);
        if ((r & 0xff) == 0) {
            uint32_t f = GAME_VAR(uint32_t, Command_State);
            GAME_VAR(uint32_t, Command_State) = f & 0xffffbfff;
        }
        return;
    }
    GAME_VAR(uint32_t, Command_State) = flags ^ (((flags + 1) ^ flags) & 0x7f);

    uint32_t g = GAME_VAR(uint32_t, Event_Current);
    uint32_t h = GAME_VAR(uint32_t, Event_Arg2);
    uint32_t sub = *(uint32_t *)(GAME_VAR(uint32_t, 0x5f3280) + 0x133c) + 0x224;
    uint8_t *sp = (uint8_t *)guest_frame();

    if (g & 0x8000) {
        int32_t a = (int32_t)((g >> 16) & 0xffff);
        int32_t b = (int32_t)(h & 0xffff);
        int32_t c = (int32_t)((h >> 16) & 0xffff);
        int32_t qa = a / 10;
        int32_t ra = a % 10;
        int32_t qb = b / 100;
        int32_t rb = b % 100;
        int32_t qc = c / 1000;
        int32_t rc = c % 1000;
        int32_t e = qc + 10 * rb;
        int32_t f = qb + 100 * ra;
        int32_t halfA = (e - qa) / 2;
        int32_t halfB = (rc - f) / 2;
        *(uint32_t *)(sp + 0x0) = (uint32_t)halfA;
        *(uint32_t *)(sp + 0x8) = (uint32_t)(qa + halfA);
        *(uint32_t *)(sp + 0x4) = (uint32_t)halfB;
        *(uint32_t *)(sp + 0xc) = (uint32_t)(f + halfB);
        CALL(Game_SetVec, sub, (uint32_t)(sp + 0x8), (uint32_t)(sp + 0x0));
    } else {
        uint32_t a = (g >> 16) & 0xffff;
        uint32_t b = h & 0xffff;
        uint32_t c = (h >> 16) & 0xffff;
        *(uint32_t *)(sp + 0xc) = b;
        *(uint32_t *)(sp + 0x8) = a;
        CALL(sub_48d190, sub, (uint32_t)(sp + 0x8), c);
    }
}
