#include "../decomp.h"

/* initializes a large game object, constructing its member subobjects and setting their vtables in order */
GAME_FN(0x485a70, THISCALL, void, sub_485a70, (uint8_t *self)) {
    uint32_t v;
    uint32_t obj;
    uint32_t vt;

    FIELD(uint32_t, self, 0x11e4) = 0x5db008;
    CALL(SharedRef_Release_448db0, self + 0x11e4);
    FIELD(uint32_t, self, 0x11e4) = 0x5da448;

    CALL(RefString_Release, self + 0x11d4, 1);
    CALL(sub_40eb30, self + 0x1158);
    CALL(sub_45cfe0, self + 0x1148);

    CALL(Vector_DestroyAll, self + 0x1134);
    FIELD(uint32_t, self, 0x1124) = 0x5db058;
    CALL(SharedRef_Release, self + 0x1124);
    FIELD(uint32_t, self, 0x1124) = 0x5da448;

    FIELD(uint32_t, self, 0x1114) = STR(0x5dbc78, " bH");
    CALL(SharedRef_Release, self + 0x1114);
    FIELD(uint32_t, self, 0x1114) = 0x5da448;

    FIELD(uint32_t, self, 0x518) = 0x5db7ec;
    CALL(Vector_DestroyAll, self + 0x10f8);
    CALL(Object_Cleanup_46a930, self + 0xf94);
    CALL(Vector_DestroyAll, self + 0xf80);

    FIELD(uint32_t, self, 0xf70) = 0x5db7f0;
    CALL(SharedRef_Release, self + 0xf70);
    FIELD(uint32_t, self, 0xf70) = 0x5da448;
    CALL(RefNode_Destroy_448fd0, self + 0xf60);

    CALL(VectorDtorIterator_5c3c2d, (uint32_t)(self + 0xe7c), 0x18, 9, AT_Vector_FreeEntries);
    CALL(VectorDtorIterator_5c3c2d, (uint32_t)(self + 0xe0c), 0x1c, 4, AT_Holder_ReleaseData);
    CALL(VectorDtorIterator_5c3c2d, (uint32_t)(self + 0x724), 0xd8, 8, AT_Obj_Destroy_463a40);

    CALL(sub_40ddb0, self + 0x62c);
    CALL(VectorDtorIterator_5c3c2d, (uint32_t)(self + 0x5c8), 0x10, 4, AT_Vector_DestroyAll);
    CALL(VectorDtorIterator_5c3c2d, (uint32_t)(self + 0x588), 0x10, 4, AT_Vector_DestroyAll);
    CALL(SharedRef_Dtor_477a00, self + 0x578);
    CALL(VectorDtorIterator_5c3c2d, (uint32_t)(self + 0x538), 0x10, 4, AT_Vector_DestroyAll);

    CALL(sub_4a9db0, self + 0x48c);

    CALL(sub_40ddb0, self + 0x400);
    CALL(SharedRefHolder_Dtor, self + 0x39c);
    CALL(sub_4a9db0, self + 0x31c);
    CALL(sub_40ddb0, self + 0x290);
    CALL(sub_41b080, self + 0xa0);

    FIELD(uint32_t, self, 0x9c) = 0x5da888;

    v = GAME_VAR(uint32_t, 0x5f2ff0) - 1;
    GAME_VAR(uint32_t, 0x5f2ff0) = v;
    if (v == 0) {
        obj = GAME_VAR(uint32_t, 0x5f2ff8);
        if (obj != 0) {
            vt = *(uint32_t *)obj;
            CALL_THIS(*(uint32_t *)(vt + 0x34), (void *)obj, 1);
            GAME_VAR(uint32_t, 0x5f2ff8) = 0;
        }
        obj = GAME_VAR(uint32_t, 0x5f2ff4);
        if (obj != 0) {
            vt = *(uint32_t *)obj;
            CALL_THIS(*(uint32_t *)(vt + 0x34), (void *)obj, 1);
            GAME_VAR(uint32_t, 0x5f2ff4) = 0;
        }
    }

    CALL(RefString_Release, self + 0x8c, 1);
    CALL(sub_40eb30, self + 0x10);
    FIELD(uint32_t, self, 0x0) = 0x5db258;
}
