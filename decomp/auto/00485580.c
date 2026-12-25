#include "../decomp.h"

/* initializes several subobjects and their vtables, then releases two globals on the last counter decrement */
GAME_FN(0x485580, THISCALL, void, sub_485580, (uint8_t *self)) {
    uint8_t *p = self;

    CALL(Vector_DestroyAll, p + 0x61e4);
    FIELD(uint32_t, p, 0x61d4) = 0x5db058;
    CALL(SharedRef_Release, p + 0x61d4);
    FIELD(uint32_t, p, 0x61d4) = 0x5da448;

    FIELD(uint32_t, p, 0x61a4) = 0x5db008;
    CALL(SharedRef_Release_448db0, p + 0x61a4);
    FIELD(uint32_t, p, 0x61a4) = 0x5da448;
    CALL(sub_40ddb0, p + 0x6118);
    CALL(sub_45cfe0, p + 0x6108);

    FIELD(uint32_t, p, 0x60dc) = 0x5db008;
    CALL(SharedRef_Release_448db0, p + 0x60dc);
    FIELD(uint32_t, p, 0x60dc) = 0x5da448;
    CALL(sub_40ddb0, p + 0x6050);
    CALL(sub_45cfe0, p + 0x6040);

    FIELD(uint32_t, p, 0x6014) = 0x5db008;
    CALL(SharedRef_Release_448db0, p + 0x6014);
    FIELD(uint32_t, p, 0x6014) = 0x5da448;
    CALL(sub_40ddb0, p + 0x5f88);
    CALL(sub_45cfe0, p + 0x5f78);

    FIELD(uint32_t, p, 0x5f68) = STR(0x5dbc78, " bH");
    CALL(SharedRef_Release, p + 0x5f68);
    FIELD(uint32_t, p, 0x5f68) = 0x5da448;

    FIELD(uint32_t, p, 0x536c) = 0x5db7ec;
    CALL(Vector_DestroyAll, p + 0x5f4c);
    CALL(Object_Cleanup_46a930, p + 0x5de8);
    CALL(Vector_DestroyAll, p + 0x5dd4);
    CALL(SharedRef_Dtor_477ae0, p + 0x5dc4);
    CALL(RefNode_Destroy_448fd0, p + 0x5db4);

    CALL(VectorDtorIterator_5c3c2d, p + 0x5cd0, 0x18, 9, AT_Vector_FreeEntries);
    CALL(VectorDtorIterator_5c3c2d, p + 0x5c60, 0x1c, 4, AT_Holder_ReleaseData);
    CALL(VectorDtorIterator_5c3c2d, p + 0x5578, 0xd8, 8, AT_Obj_Destroy_463a40);

    CALL(sub_40ddb0, p + 0x5480);

    CALL(VectorDtorIterator_5c3c2d, p + 0x541c, 0x10, 4, AT_Vector_DestroyAll);
    CALL(VectorDtorIterator_5c3c2d, p + 0x53dc, 0x10, 4, AT_Vector_DestroyAll);

    CALL(SharedRef_Dtor_477a00, p + 0x53cc);
    CALL(VectorDtorIterator_5c3c2d, p + 0x538c, 0x10, 4, AT_Vector_DestroyAll);

    CALL(sub_4a9db0, p + 0x52dc);
    CALL(sub_4a9db0, p + 0x5254);
    CALL(sub_46c5f0, p + 0x48c);
    CALL(Obj_Dtor_46eb80, p + 0x39c);
    CALL(sub_4a9db0, p + 0x31c);
    CALL(sub_40ddb0, p + 0x290);
    CALL(sub_41b080, p + 0xa0);

    FIELD(uint32_t, p, 0x9c) = 0x5da888;

    {
        uint32_t count = GAME_VAR(uint32_t, 0x5f2ff0) - 1;
        GAME_VAR(uint32_t, 0x5f2ff0) = count;
        if (count == 0) {
            void *obj = (void *)GAME_VAR(uint32_t, 0x5f2ff8);
            if (obj != 0) {
                uint32_t *vt = (uint32_t *)*(uint32_t *)obj;
                CALL_THIS(vt[13], obj, 1);
                GAME_VAR(uint32_t, 0x5f2ff8) = 0;
            }
            obj = (void *)GAME_VAR(uint32_t, 0x5f2ff4);
            if (obj != 0) {
                uint32_t *vt = (uint32_t *)*(uint32_t *)obj;
                CALL_THIS(vt[13], obj, 1);
                GAME_VAR(uint32_t, 0x5f2ff4) = 0;
            }
        }
    }

    CALL(sub_40ddb0, p + 0x10);
    FIELD(uint32_t, p, 0) = 0x5db258;
}
