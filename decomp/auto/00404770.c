#include "../decomp.h"

typedef struct SharedRef SharedRef;
struct SharedRef {
    void **vtbl;        /* 0x00 */
    void **obj;         /* 0x04 */
    SharedRef *next;    /* 0x08 */
    SharedRef *prev;    /* 0x0c */
};

/* per-frame tick: every 128 ticks queue a new object on the game's list, otherwise poll list entries */
GAME_FN(0x404770, CDECLCALL, void, sub_404770, (void)) {
    if ((GAME_VAR(uint32_t, Command_State) & 0x7f) == 0) {
        uint16_t w = GAME_VAR(uint16_t, Event_Arg1);
        if (w < 3) {
            int32_t s = w;
            uint8_t a = (uint8_t)(~GAME_VAR(uint8_t, Duel_Seats)) & 1;
            uint8_t c = (uint8_t)(GAME_VAR(uint16_t, Event_Current) >> 15);
            if (c == a) {
                if (s < 2) s = (s == 0);
                else s = 2;
            }
            uint32_t mem = CALL(new_54a1d0, 0xa8);
            uint32_t obj;
            if (mem != 0) obj = CALL(sub_451b80, mem, (uint32_t)s, 0);
            else obj = 0;
            uint32_t g = GAME_VAR(uint32_t, 0x5f3280);
            SharedRef local;
            uint32_t list = g + 0x1328;
            local.prev = NULL;
            local.vtbl = (void **)0x5da438;
            local.next = NULL;
            local.obj = NULL;
            CALL_THIS(GAME_VAR(uint32_t, 0x5da43c), &local);
            if (obj != 0) {
                local.obj = (void **)obj;
                local.prev = &local;
                local.next = &local;
            }
            CALL(Vec16_Insert_40c3e0, list, FIELD(uint32_t, list, 8), &local);
            local.vtbl = (void **)0x5da438;
            CALL(SharedRef_Release, &local);
        }
        {
            uint32_t v = GAME_VAR(uint32_t, Command_State);
            uint32_t d = ((v + 1) ^ v) & 0x7f;
            GAME_VAR(uint32_t, Command_State) = v ^ d;
        }
        return;
    } else {
        uint32_t g = GAME_VAR(uint32_t, 0x5f3280);
        uint32_t it = FIELD(uint32_t, g, 0x132c);
        uint32_t endp = g + 0x1330;
        uint32_t end = FIELD(uint32_t, g, 0x1330);
        while (it != end) {
            uint32_t o = FIELD(uint32_t, it, 4);
            uint32_t vt = FIELD(uint32_t, o, 0);
            uint32_t r = CALL_THIS(FIELD(uint32_t, vt, 4), o);
            if ((r & 0xff) != 0) return;
            end = FIELD(uint32_t, endp, 0);
            it += 0x10;
        }
        GAME_VAR(uint32_t, Command_State) = GAME_VAR(uint32_t, Command_State) & 0xffffbfff;
    }
}
