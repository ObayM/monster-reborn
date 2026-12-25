#include "../decomp.h"

/* Tick handler for a card/announcement queue: every 0x80th tick it builds a new
   manager object, wraps it in a 16-byte shared reference and appends it to the
   global vector; otherwise it polls the vector entries and, if none reports done,
   fires the global completion call and clears the pending flag. */
typedef struct MsgRef MsgRef;
struct MsgRef {
    uint32_t vptr;    /* 0x00 */
    uint32_t payload; /* 0x04 */
    uint32_t next;    /* 0x08 */
    uint32_t prev;    /* 0x0c */
};
_Static_assert(offsetof(MsgRef, vptr) == 0 && offsetof(MsgRef, payload) == 4 &&
               offsetof(MsgRef, next) == 8 && offsetof(MsgRef, prev) == 0xc, "MsgRef");

GAME_FN(0x40a0d0, CDECLCALL, uint32_t, sub_40a0d0, (void)) {
    uint32_t cardid;
    uint32_t g;
    uint32_t heap;
    uint32_t p;
    uint32_t end;
    uint32_t obj;
    uint32_t payload;
    uint32_t v2;
    uint32_t v4;
    uint32_t fn;
    MsgRef local;

    cardid = CALL(Card_FromKind, (uint32_t)GAME_VAR(uint16_t, Event_Arg3)) & 0xffffu;
    g = GAME_VAR(uint32_t, Command_State);
    if ((g & 0x7fu) != 0) {
        heap = GAME_VAR(uint32_t, 0x5f3280);
        p = FIELD(uint32_t, (void *)heap, 0x132c);
        end = FIELD(uint32_t, (void *)heap, 0x1330);
        if (p != end) {
            do {
                uint32_t sub = FIELD(uint32_t, (void *)p, 4);
                uint32_t vtbl = FIELD(uint32_t, (void *)sub, 0);
                uint32_t r;
                fn = FIELD(uint32_t, (void *)vtbl, 4);
                r = CALL_THIS(fn, sub);
                if ((r & 0xffu) != 0) {
                    return r;
                }
                end = FIELD(uint32_t, (void *)heap, 0x1330);
                p += 0x10;
            } while (p != end);
        }
        CALL(Place_AddLink,
                   (uint32_t)GAME_VAR(uint16_t, Event_Arg2),
                   (uint32_t)GAME_VAR(uint16_t, Event_Arg1),
                   1);
        g = GAME_VAR(uint32_t, Command_State) & 0xffffbfffu;
        GAME_VAR(uint32_t, Command_State) = g;
        return g;
    }

    g = g ^ (((g + 1) ^ g) & 0x7fu);
    GAME_VAR(uint32_t, Command_State) = g;

    v2 = (uint32_t)GAME_VAR(uint16_t, Event_Arg1);
    v4 = GAME_VAR(uint32_t, Event_Arg2);
    v2 = (v2 & 1u) | ((v2 >> 7) & 0x3eu);
    v4 = (v4 & 1u) | ((v4 >> 7) & 0x3eu);

    obj = CALL(new_54a1d0, 0x20);
    if (obj != 0) {
        payload = CALL(CardList_Init_456490, obj, cardid, (uint32_t)&v4, (uint32_t)&v2);
    } else {
        payload = 0;
    }

    heap = GAME_VAR(uint32_t, 0x5f3280);
    local.payload = 0;
    local.vptr = 0x5da438;
    local.prev = 0;
    local.next = 0;
    fn = GAME_VAR(uint32_t, 0x5da43c);
    CALL_THIS(fn, (uint32_t)&local);
    if (payload != 0) {
        local.payload = payload;
        local.prev = (uint32_t)&local;
        local.next = (uint32_t)&local;
    }
    end = FIELD(uint32_t, (void *)heap, 0x1330);
    CALL(Vec16_Insert_40c3e0, heap + 0x1328, end, (uint32_t)&local);
    return CALL(SharedRef_Dtor_40c240, (uint32_t)&local);
}
