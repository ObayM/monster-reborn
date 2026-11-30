#include "../decomp.h"

/* inline body of a SharedRef release plus vtable resets, as used by the owner's destructor */
static void SharedRefInlineRelease_41eed0(uint32_t *p) {
    uint32_t next;
    p[0] = 0x5da880;
    next = p[2];
    if (next != 0) {
        if (next == (uint32_t)p) {
            if (p[1] != 0) {
                CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, p[1], 0), 0), p[1], 1);
            }
        } else {
            FIELD(uint32_t, next, 0xc) = p[3];
            FIELD(uint32_t, p[3], 8) = p[2];
        }
        p[3] = 0;
        p[2] = 0;
    }
    p[1] = 0;
    p[0] = 0x5da448;
}

/* destructor of an object holding four shared refs plus one released via SharedRef_Release; manages global refcount */
GAME_FN(0x41eed0, THISCALL, void, Obj_Destroy_41eed0, (uint32_t *self)) {
    int32_t id = (int32_t)self[1];
    if (id >= 0) {
        uint32_t o = GAME_VAR(uint32_t, 0x5f2ff8);
        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, o, 0), 0xc), o, (uint32_t)id);
        o = GAME_VAR(uint32_t, 0x5f2ff4);
        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, o, 0), 0xc), o, self[1]);
    }
    SharedRefInlineRelease_41eed0(self + 0x12);
    SharedRefInlineRelease_41eed0(self + 0xe);
    SharedRefInlineRelease_41eed0(self + 0xa);
    SharedRefInlineRelease_41eed0(self + 6);
    self[2] = 0x5da880;
    CALL_THIS(0x443050, (uint32_t)(self + 2));
    self[2] = 0x5da448;
    self[0] = 0x5da888;
    GAME_VAR(uint32_t, 0x5f2ff0) = GAME_VAR(uint32_t, 0x5f2ff0) - 1;
    if (GAME_VAR(uint32_t, 0x5f2ff0) == 0) {
        uint32_t o = GAME_VAR(uint32_t, 0x5f2ff8);
        if (o != 0) {
            CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, o, 0), 0x34), o, 1);
            GAME_VAR(uint32_t, 0x5f2ff8) = 0;
        }
        o = GAME_VAR(uint32_t, 0x5f2ff4);
        if (o != 0) {
            CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, o, 0), 0x34), o, 1);
            GAME_VAR(uint32_t, 0x5f2ff4) = 0;
        }
    }
}
