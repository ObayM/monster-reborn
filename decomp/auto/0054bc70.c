#include "../decomp.h"

/* constructs an object: installs vtables, constructs subobjects, and initializes state fields */
GAME_FN(0x54bc70, THISCALL, void *, Movie_Construct, (uint8_t *self)) {
    uint8_t local_byte;
    uint8_t flag;
    uint8_t global_byte;
    uint32_t obj;
    uint32_t vtbl;
    uint32_t fn;
    uint32_t alloc;
    uint32_t res;
    uint32_t value;

    FIELD(uint32_t, self, 0x00) = 0x005dcc20;
    CALL(UnderHook_Construct, (void *)(self + 0x04));
    CALL(Surface_Construct, (void *)(self + 0x14));
    CALL(Surface_Construct, (void *)(self + 0x94));
    CALL(CanvasRef_Construct, (void *)(self + 0x114));
    CALL(GameFile_Construct, (void *)(self + 0x130));

    local_byte = ORIG_STACK(uint8_t, 0x0f);
    FIELD(uint8_t, self, 0x160) = local_byte;
    CALL(WideString_Tidy, (void *)(self + 0x160), 0);

    FIELD(uint8_t, self, 0x1c4) = 0;
    FIELD(uint32_t, self, 0x1c8) = 0;
    FIELD(uint32_t, self, 0x00) = ADDR(Movie_Vtable);
    FIELD(uint32_t, self, 0x04) = ADDR(Movie_HookVtable);
    FIELD(uint32_t, self, 0x1a8) = 0;
    FIELD(uint32_t, self, 0x1ac) = 0;
    FIELD(uint32_t, self, 0x1b0) = 0;
    FIELD(uint32_t, self, 0x1b4) = 0;
    FIELD(uint32_t, self, 0x1b8) = 0;
    FIELD(uint32_t, self, 0x1bc) = 0;

    flag = FIELD(uint8_t, self, 0x1c4);
    FIELD(uint8_t, self, 0x1c4) = 0;
    if (flag == 0) {
        FIELD(uint32_t, self, 0x1c8) = 0;
    } else {
        obj = FIELD(uint32_t, self, 0x1c8);
        FIELD(uint32_t, self, 0x1c8) = 0;
        if (obj != 0) {
            vtbl = FIELD(uint32_t, (void *)obj, 0x00);
            fn = FIELD(uint32_t, (void *)vtbl, 0x00);
            CALL_THIS(fn, (void *)obj, 1);
        }
    }

    alloc = CALL(Mem_Alloc, 8);
    if (alloc == 0) {
        res = 0;
    } else {
        res = CALL(MovieStream_Construct, (void *)alloc);
    }
    FIELD(uint32_t, self, 0x1c8) = res;
    FIELD(uint8_t, self, 0x1c4) = 1;

    global_byte = Movie_HasDirectShow;
    FIELD(uint8_t, self, 0x179) = global_byte;

    obj = FIELD(uint32_t, self, 0x1c8);
    value = FIELD(uint32_t, (void *)obj, 0x04);

    FIELD(uint32_t, self, 0x1a0) = 0;
    FIELD(uint32_t, self, 0x198) = 0;
    FIELD(uint32_t, self, 0x1a8) = value;
    FIELD(uint8_t, self, 0x12d) = 0;
    FIELD(uint8_t, self, 0x178) = 0;
    FIELD(uint8_t, self, 0x120) = 0;
    FIELD(uint32_t, self, 0x174) = 0;
    FIELD(uint32_t, self, 0x190) = 0;
    FIELD(uint32_t, self, 0x170) = 0;
    FIELD(uint32_t, self, 0x128) = 0;
    FIELD(uint32_t, self, 0x124) = 0;
    FIELD(uint32_t, self, 0x180) = 0;
    FIELD(uint32_t, self, 0x17c) = 0;
    FIELD(uint32_t, self, 0x188) = 0;
    FIELD(uint32_t, self, 0x184) = 0;
    FIELD(uint8_t, self, 0x12e) = 0;
    FIELD(uint8_t, self, 0x18c) = 0;
    FIELD(uint8_t, self, 0x18d) = 0;
    FIELD(uint32_t, self, 0x1a4) = 0;
    FIELD(uint32_t, self, 0x19c) = 0;

    return self;
}
