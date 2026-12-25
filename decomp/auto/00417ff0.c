#include "../decomp.h"

/* initializes a shared reference from one of three sources and inserts it into a container */
GAME_FN(0x417ff0, THISCALL, void, VSRef_InitAndInsert, (uint8_t *self)) {
    uint32_t owner;
    uint32_t sub;
    uint32_t vtbl;
    uint32_t fn;
    uint32_t sel;
    uint32_t ebx;
    uint32_t pos;
    uint32_t alloc;
    uint32_t slot_addr;
    uint8_t *frame;
    uint8_t *slot;
    uint8_t *self14;

    owner = FIELD(uint32_t, self, 0x0c);
    CALL(sub_5664f0, (void *)(owner + 0x410));

    owner = FIELD(uint32_t, self, 0x0c);
    sub = owner + 0x248;
    vtbl = FIELD(uint32_t, (void *)sub, 0);
    fn = FIELD(uint32_t, (void *)vtbl, 0x18);
    CALL_THIS(fn, (void *)sub);

    frame = (uint8_t *)guest_frame();
    slot = frame + 0x14;
    slot_addr = (uint32_t)slot;
    sel = GAME_VAR(uint32_t, 0x5f2fcc);

    if (sel == 0) {
        ebx = CALL(Object_New);
        self14 = self + 0x14;

        FIELD(uint32_t, frame, 0x18) = 0;
        FIELD(uint32_t, frame, 0x14) = 0x5da438;
        FIELD(uint32_t, frame, 0x20) = 0;
        FIELD(uint32_t, frame, 0x1c) = 0;

        fn = GAME_VAR(uint32_t, 0x5da43c);
        CALL_THIS(fn, slot);

        if (ebx != 0) {
            FIELD(uint32_t, frame, 0x18) = ebx;
            FIELD(uint32_t, frame, 0x20) = slot_addr;
            FIELD(uint32_t, frame, 0x1c) = slot_addr;
        }

        pos = FIELD(uint32_t, self, 0x1c);
        CALL(Vec16_Insert_40c3e0, self14, pos, slot);

        FIELD(uint32_t, frame, 0x14) = 0x5da438;
        CALL(SharedRef_Release, slot);
    } else if (sel == 1) {
        ebx = CALL(sub_415af0);
        self14 = self + 0x14;

        FIELD(uint32_t, frame, 0x18) = 0;
        FIELD(uint32_t, frame, 0x14) = 0x5da438;
        FIELD(uint32_t, frame, 0x20) = 0;
        FIELD(uint32_t, frame, 0x1c) = 0;

        fn = GAME_VAR(uint32_t, 0x5da43c);
        CALL_THIS(fn, slot);

        if (ebx != 0) {
            FIELD(uint32_t, frame, 0x18) = ebx;
            FIELD(uint32_t, frame, 0x20) = slot_addr;
            FIELD(uint32_t, frame, 0x1c) = slot_addr;
        }

        pos = FIELD(uint32_t, self, 0x1c);
        CALL(Vec16_Insert_40c3e0, self14, pos, slot);

        FIELD(uint32_t, frame, 0x14) = 0x5da438;
        CALL(SharedRef_Release, slot);
    } else if (sel == 2) {
        alloc = CALL(new_54a1d0, 0xa0);
        FIELD(uint32_t, frame, 0x10) = alloc;

        if (alloc != 0) {
            ebx = CALL(GameObj_Construct, (void *)alloc);
        } else {
            ebx = 0;
        }

        self14 = self + 0x14;

        FIELD(uint32_t, frame, 0x18) = 0;
        FIELD(uint32_t, frame, 0x14) = 0x5da438;
        FIELD(uint32_t, frame, 0x20) = 0;
        FIELD(uint32_t, frame, 0x1c) = 0;

        fn = GAME_VAR(uint32_t, 0x5da43c);
        CALL_THIS(fn, slot);

        if (ebx != 0) {
            FIELD(uint32_t, frame, 0x18) = ebx;
            FIELD(uint32_t, frame, 0x20) = slot_addr;
            FIELD(uint32_t, frame, 0x1c) = slot_addr;
        }

        pos = FIELD(uint32_t, self, 0x1c);
        CALL(Vector_InsertN_40c570, self14, pos, 1, slot);

        FIELD(uint32_t, frame, 0x14) = 0x5da438;
        CALL(SharedRef_Release, slot);
    }
}
