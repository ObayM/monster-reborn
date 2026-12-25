#include "../decomp.h"

static uint32_t ReadVtMethod(uint8_t *obj, uint32_t off) {
    uint32_t vt = FIELD(uint32_t, obj, 0);
    return FIELD(uint32_t, (uint8_t *)(uintptr_t)vt, off);
}

/* advances a state machine and performs its indexed object updates */
GAME_FN(0x415580, THISCALL, uint32_t, BustUpStart_Update, (uint8_t *self)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint8_t *gbase = (uint8_t *)(uintptr_t)(uint32_t)Game_Instance;
    uint8_t *mgr = gbase + 0x38c;
    uint8_t *globalObj;

    if (FIELD(uint32_t, mgr, 0x28) == 0) {
        uint32_t created = CALL(Surface_MakeNew);
        uint8_t *obj3b0 = mgr + 0x24;
        CALL_THIS(ReadVtMethod(obj3b0, 4), obj3b0);
        if (created != 0) {
            FIELD(uint32_t, mgr, 0x28) = created;
            FIELD(uint32_t, mgr, 0x30) = (uint32_t)(uintptr_t)obj3b0;
            FIELD(uint32_t, mgr, 0x2c) = (uint32_t)(uintptr_t)obj3b0;
        }
        uint8_t *obj = (uint8_t *)(uintptr_t)FIELD(uint32_t, mgr, 0x28);
        CALL_THIS(ReadVtMethod(obj, 0x68), obj, 0x320, 0x258, 0);
        obj = (uint8_t *)(uintptr_t)FIELD(uint32_t, mgr, 0x28);
        *(uint8_t *)(obj + 0x7a) = 1;
    }

    globalObj = (uint8_t *)(uintptr_t)FIELD(uint32_t, mgr, 0x28);

    if (FIELD(uint32_t, self, 0x14) == 0) {
        uint8_t *obj68 = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x68);
        uint8_t *obj18 = self + 0x18;

        FIELD(uint32_t, frame, 0x10) = 0;
        CALL_THIS(ReadVtMethod(obj68, 0), obj68, frame + 0x10);

        uint32_t idx = FIELD(uint32_t, frame, 0x10);
        CALL_THIS(ReadVtMethod(obj18, 8), obj18, idx, 0xffffffff);

        uint8_t *arr40 = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x40);
        uint32_t idx40 = FIELD(uint32_t, frame, 0x10);
        FIELD(uint32_t, arr40, idx40 * 4) = 0;

        uint8_t *arr78 = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x78);
        uint32_t idx78 = FIELD(uint32_t, frame, 0x10);
        uint32_t val = FIELD(uint32_t, arr78, idx78 * 8 + 4);
        CALL_THIS(ReadVtMethod(globalObj, 0x0c), globalObj, val, 0, 0, 0, 0, 0);
    }

    if (FIELD(uint32_t, self, 0x14) == 0x80) {
        uint8_t *arr20 = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x20);
        uint8_t *obj68 = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x68);
        uint8_t *obj18 = self + 0x18;
        uint32_t x1 = FIELD(uint32_t, arr20, 0x0c);

        FIELD(uint32_t, frame, 0x14) = 1;
        FIELD(uint32_t, frame, 0x10) = x1;
        CALL_THIS(ReadVtMethod(obj68, 0), obj68, frame + 0x14);

        uint32_t idx1 = FIELD(uint32_t, frame, 0x14);
        CALL_THIS(ReadVtMethod(obj18, 8), obj18, idx1, 0xffffffff);

        uint8_t *arr40 = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x40);
        uint32_t idx40 = FIELD(uint32_t, frame, 0x14);
        FIELD(uint32_t, arr40, idx40 * 4) = 0;

        int32_t q1 = (int32_t)x1 / 1000;
        int32_t r1 = (int32_t)x1 % 1000;

        uint32_t vt = FIELD(uint32_t, globalObj, 0);
        FIELD(uint32_t, frame, 0x10) = vt;

        uint8_t *arr78 = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x78);
        uint32_t idx78 = FIELD(uint32_t, frame, 0x14);
        uint32_t val1 = FIELD(uint32_t, arr78, idx78 * 8 + 4);
        CALL_THIS(ReadVtMethod(globalObj, 0x4c), globalObj,
                  val1, (uint32_t)q1, (uint32_t)r1, 0, 0, 0);
        CALL_THIS(ReadVtMethod(obj18, 0x0c), obj18, 1);

        arr20 = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x20);
        obj68 = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x68);
        uint32_t x2 = FIELD(uint32_t, arr20, 0x14);

        FIELD(uint32_t, frame, 0x14) = 2;
        FIELD(uint32_t, frame, 0x10) = x2;
        CALL_THIS(ReadVtMethod(obj68, 0), obj68, frame + 0x14);

        uint32_t idx2 = FIELD(uint32_t, frame, 0x14);
        CALL_THIS(ReadVtMethod(obj18, 8), obj18, idx2, 0xffffffff);

        arr40 = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x40);
        idx40 = FIELD(uint32_t, frame, 0x14);
        FIELD(uint32_t, arr40, idx40 * 4) = 0;

        int32_t q2 = (int32_t)x2 / 1000;
        int32_t r2 = (int32_t)x2 % 1000;

        vt = FIELD(uint32_t, globalObj, 0);
        FIELD(uint32_t, frame, 0x10) = vt;

        arr78 = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x78);
        idx78 = FIELD(uint32_t, frame, 0x14);
        uint32_t val2 = FIELD(uint32_t, arr78, idx78 * 8 + 4);
        CALL_THIS(ReadVtMethod(globalObj, 0x4c), globalObj,
                  val2, (uint32_t)q2, (uint32_t)r2, 0, 0, 0);
        CALL_THIS(ReadVtMethod(obj18, 0x0c), obj18, 2);

        uint32_t key = FIELD(uint32_t, self, 0x10) + 7;
        arr20 = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x20);

        FIELD(uint32_t, frame, 0x18) = key;
        FIELD(uint32_t, frame, 0x14) = key;
        uint32_t x3 = FIELD(uint32_t, arr20, key * 8 + 4);

        obj68 = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x68);
        FIELD(uint32_t, frame, 0x10) = x3;
        CALL_THIS(ReadVtMethod(obj68, 0), obj68, frame + 0x14);

        uint32_t idx3 = FIELD(uint32_t, frame, 0x14);
        CALL_THIS(ReadVtMethod(obj18, 8), obj18, idx3, 0xffffffff);

        arr40 = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x40);
        idx40 = FIELD(uint32_t, frame, 0x14);
        FIELD(uint32_t, arr40, idx40 * 4) = 0;

        int32_t q3 = (int32_t)x3 / 1000;
        int32_t r3 = (int32_t)x3 % 1000;

        vt = FIELD(uint32_t, globalObj, 0);
        FIELD(uint32_t, frame, 0x10) = vt;

        arr78 = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x78);
        idx78 = FIELD(uint32_t, frame, 0x14);
        uint32_t val3 = FIELD(uint32_t, arr78, idx78 * 8 + 4);
        CALL_THIS(ReadVtMethod(globalObj, 0x4c), globalObj,
                  val3, (uint32_t)q3, (uint32_t)r3, 0, 0, 0);

        uint32_t keyArg = FIELD(uint32_t, frame, 0x18);
        CALL_THIS(ReadVtMethod(obj18, 0x0c), obj18, keyArg);

        uint32_t handle = FIELD(uint32_t, self, 0x10) + 0x10000025;
        CALL(Sound_Play, handle, 0);
    }

    int32_t state = (int32_t)FIELD(uint32_t, self, 0x14);
    if (state < 0x10000 && state > 0x180) {
        uint32_t handle = FIELD(uint32_t, self, 0x10) + 0x10000025;
        uint32_t result = CALL(Audio_IsFinished, handle);
        if ((uint8_t)result != 0) {
            FIELD(uint32_t, self, 0x14) = 0x10000;
            return result;
        }
    }

    uint32_t next = FIELD(uint32_t, self, 0x14) + 4;
    FIELD(uint32_t, self, 0x14) = next;
    return next;
}
