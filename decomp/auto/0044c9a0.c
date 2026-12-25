#include "../decomp.h"

/* destructor of a large object: tears down embedded members, then the 0x10-byte element vector at +4 */
static void Rel3020_44c9a0(void) {
    GAME_VAR(int32_t, 0x5f3020) = GAME_VAR(int32_t, 0x5f3020) - 1;
    if (GAME_VAR(int32_t, 0x5f3020) == 0) {
        uint32_t obj = GAME_VAR(uint32_t, 0x5f3024);
        if (obj != 0) {
            CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, obj, 0), 0x34), obj, 1);
            GAME_VAR(uint32_t, 0x5f3024) = 0;
        }
    }
}

static void Rel2fd0_44c9a0(void) {
    GAME_VAR(int32_t, 0x5f2fd0) = GAME_VAR(int32_t, 0x5f2fd0) - 1;
    if (GAME_VAR(int32_t, 0x5f2fd0) == 0) {
        uint32_t a = GAME_VAR(uint32_t, 0x5f2fd4);
        if (a != 0) {
            CALL(Obj_Delete, a, 1);
            GAME_VAR(uint32_t, 0x5f2fd4) = 0;
        }
        uint32_t obj = GAME_VAR(uint32_t, 0x5f2fd8);
        if (obj != 0) {
            CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, obj, 0), 0x34), obj, 1);
            GAME_VAR(uint32_t, 0x5f2fd8) = 0;
        }
    }
}

static void Member_44c9a0(uint8_t *p) {
    FIELD(uint32_t, p, 0) = 0x5dac94;
    Rel3020_44c9a0();
    FIELD(uint32_t, p, 0) = 0x5da868;
    Rel2fd0_44c9a0();
    CALL(sub_413e90, p + 0xac);
    CALL(Obj_Destroy_41eed0, p + 0x54);
    CALL(sub_45cfe0, p);
}

GAME_FN(0x44c9a0, THISCALL, void, sub_44c9a0, (uint8_t *self)) {
    uint8_t *p;

    p = self + 0x3a0;
    FIELD(uint32_t, p, 0) = 0x5dac94;
    Rel3020_44c9a0();
    CALL(sub_4188f0, p);

    p = self + 0x2e0;
    Member_44c9a0(p);

    p = self + 0x220;
    Member_44c9a0(p);

    p = self + 0x160;
    FIELD(uint32_t, p, 0) = 0x5dac94;
    Rel3020_44c9a0();
    CALL(sub_4188f0, p);

    CALL(VectorDtorIterator_5c3c2d, self + 0x110, 0x10, 5, AT_SharedRef_Dtor_40c330);
    CALL(VectorDtorIterator_5c3c2d, self + 0x10, 0x10, 0x10, AT_SharedRef_Dtor_40c330);

    {
        uint8_t *end = FIELD(uint8_t *, self, 8);
        uint8_t *cur = FIELD(uint8_t *, self, 4);
        while (cur != end) {
            CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, cur, 0), 0), cur, 0);
            cur += 0x10;
        }
    }
    CALL(sub_54a2d0, FIELD(uint32_t, self, 4));
    FIELD(uint32_t, self, 4) = 0;
    FIELD(uint32_t, self, 8) = 0;
    FIELD(uint32_t, self, 0xc) = 0;
}
