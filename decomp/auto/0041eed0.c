#include "../decomp.h"

static uint32_t LoadU32_41eed0(uint32_t addr) {
    return *(volatile uint32_t *)(uintptr_t)addr;
}

static void StoreU32_41eed0(uint32_t addr, uint32_t value) {
    *(volatile uint32_t *)(uintptr_t)addr = value;
}

/* inline SharedRef release with vtable resets; volatile accesses preserve unaligned overlap semantics */
static void InlineSharedRefRelease_41eed0(uint32_t p) {
    StoreU32_41eed0(p, 0x5da880);
    uint32_t next = LoadU32_41eed0(p + 8);

    if (next != 0) {
        if (next == p) {
            uint32_t obj = LoadU32_41eed0(p + 4);
            if (obj != 0) {
                uint32_t vtbl = LoadU32_41eed0(obj);
                uint32_t fn = LoadU32_41eed0(vtbl);
                CALL_THIS(fn, obj, 1);
            }
        } else {
            uint32_t prev = LoadU32_41eed0(p + 0xc);
            StoreU32_41eed0(next + 0xc, prev);

            uint32_t prev2 = LoadU32_41eed0(p + 0xc);
            uint32_t next2 = LoadU32_41eed0(p + 8);
            StoreU32_41eed0(prev2 + 8, next2);
        }
        StoreU32_41eed0(p + 0xc, 0);
        StoreU32_41eed0(p + 8, 0);
    }

    StoreU32_41eed0(p + 4, 0);
    StoreU32_41eed0(p, 0x5da448);
}

/* destructor of an object containing four shared refs and one ref released through SharedRef_Release */
GAME_FN(0x41eed0, THISCALL, void, Obj_Destroy_41eed0, (uint32_t *self)) {
    uint32_t base = (uint32_t)(uintptr_t)self;
    uint32_t id = LoadU32_41eed0(base + 4);

    if ((int32_t)id >= 0) {
        uint32_t obj = GAME_VAR(uint32_t, 0x5f2ff8);
        uint32_t vtbl = LoadU32_41eed0(obj);
        uint32_t fn = LoadU32_41eed0(vtbl + 0xc);
        CALL_THIS(fn, obj, id);

        id = LoadU32_41eed0(base + 4);
        obj = GAME_VAR(uint32_t, 0x5f2ff4);
        vtbl = LoadU32_41eed0(obj);
        fn = LoadU32_41eed0(vtbl + 0xc);
        CALL_THIS(fn, obj, id);
    }

    InlineSharedRefRelease_41eed0(base + 0x48);
    InlineSharedRefRelease_41eed0(base + 0x38);
    InlineSharedRefRelease_41eed0(base + 0x28);
    InlineSharedRefRelease_41eed0(base + 0x18);

    StoreU32_41eed0(base + 8, 0x5da880);
    CALL(SharedRef_Release, base + 8);
    StoreU32_41eed0(base + 8, 0x5da448);

    StoreU32_41eed0(base, 0x5da888);

    uint32_t count = GAME_VAR(uint32_t, 0x5f2ff0) - 1;
    GAME_VAR(uint32_t, 0x5f2ff0) = count;

    if (count == 0) {
        uint32_t obj = GAME_VAR(uint32_t, 0x5f2ff8);
        if (obj != 0) {
            uint32_t vtbl = LoadU32_41eed0(obj);
            uint32_t fn = LoadU32_41eed0(vtbl + 0x34);
            CALL_THIS(fn, obj, 1);
            GAME_VAR(uint32_t, 0x5f2ff8) = 0;
        }

        obj = GAME_VAR(uint32_t, 0x5f2ff4);
        if (obj != 0) {
            uint32_t vtbl = LoadU32_41eed0(obj);
            uint32_t fn = LoadU32_41eed0(vtbl + 0x34);
            CALL_THIS(fn, obj, 1);
            GAME_VAR(uint32_t, 0x5f2ff4) = 0;
        }
    }
}
