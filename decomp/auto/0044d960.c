#include "../decomp.h"

/* initializes the object, its optional shared components and related global state */
GAME_FN(0x44d960, THISCALL, uint32_t, sub_44d960, (uint8_t *self)) {
    uint8_t *frame = (uint8_t *)guest_frame();

    uint32_t owner = FIELD(uint32_t, self, 0x0c);
    CALL_THIS(0x5664f0, (void *)(uintptr_t)(owner + 0x410));

    owner = FIELD(uint32_t, self, 0x0c);
    uint32_t obj_addr = owner + 0x248;
    uint32_t vtbl = FIELD(uint32_t, (void *)(uintptr_t)obj_addr, 0);
    uint32_t vfn = FIELD(uint32_t, (void *)(uintptr_t)vtbl, 0x18);
    CALL_THIS(vfn, (void *)(uintptr_t)obj_addr);

    GAME_VAR(uint32_t, 0x5f3280) = (uint32_t)(uintptr_t)self;
    FIELD(uint32_t, self, 0x1314) = 1;
    GAME_VAR(uint32_t, 0x5f3254) = 0;

    owner = FIELD(uint32_t, self, 0x0c);
    uint32_t ptr34 = owner + 0x38c;
    FIELD(uint32_t, self, 0x1320) = 0;
    FIELD(uint32_t, self, 0x34) = ptr34;

    if (GAME_VAR(uint32_t, 0x5f3294) == 6) {
        uint8_t *member = self + 0x1338;
        uint32_t mvtbl = FIELD(uint32_t, member, 0);
        uint32_t mfn = FIELD(uint32_t, (void *)(uintptr_t)mvtbl, 4);
        CALL_THIS(mfn, member);

        uint32_t alloc = CALL_CDECL(0x54a1d0, 0x238u);
        FIELD(uint32_t, frame, 0x10) = alloc;

        uint32_t built = 0;
        if (alloc != 0) {
            built = CALL_THIS(0x48d320, (void *)(uintptr_t)alloc);
        }

        FIELD(uint32_t, member, 4) = built;
        FIELD(uint32_t, member, 0x0c) = (uint32_t)(uintptr_t)member;
        FIELD(uint32_t, member, 0x08) = (uint32_t)(uintptr_t)member;
    }

    if (GAME_VAR(uint32_t, 0x5f3294) == 3) {
        uint8_t *vec = self + 0x1328;

        uint32_t alloc = CALL_CDECL(0x54a1d0, 0x1c0u);
        FIELD(uint32_t, frame, 0x10) = alloc;

        uint32_t obj3 = 0;
        if (alloc != 0) {
            obj3 = CALL_THIS(0x48d8f0, (void *)(uintptr_t)alloc);
        }

        uint8_t *ref = frame + 0x14;
        FIELD(uint32_t, ref, 0x04) = 0;
        FIELD(uint32_t, ref, 0x00) = 0x5da438u;
        FIELD(uint32_t, ref, 0x0c) = 0;
        FIELD(uint32_t, ref, 0x08) = 0;

        uint32_t initfn = GAME_VAR(uint32_t, 0x5da43c);
        CALL_THIS(initfn, ref);

        if (obj3 != 0) {
            FIELD(uint32_t, ref, 0x04) = obj3;
            FIELD(uint32_t, ref, 0x0c) = (uint32_t)(uintptr_t)ref;
            FIELD(uint32_t, ref, 0x08) = (uint32_t)(uintptr_t)ref;
        }

        uint32_t pos = FIELD(uint32_t, vec, 0x08);
        CALL_THIS(0x40c570, vec, (void *)(uintptr_t)pos, 1u, ref);

        FIELD(uint32_t, ref, 0x00) = 0x5da438u;
        CALL_THIS(0x443050, ref);
        FIELD(uint32_t, ref, 0x00) = 0x5da448u;
    }

    uint32_t old_b0 = GAME_VAR(uint32_t, 0x5f32b0);
    uint32_t old_ac = GAME_VAR(uint32_t, 0x5f32ac);
    GAME_VAR(uint32_t, 0x5f32c8) = 0;
    GAME_VAR(uint32_t, 0x5f32cc) = 0;

    FIELD(uint32_t, frame, 0x10) = old_b0;

    uint32_t old_c0 = GAME_VAR(uint32_t, 0x5f32c0);
    GAME_VAR(uint32_t, 0x5f32b0) = old_ac;
    uint32_t old_bc = GAME_VAR(uint32_t, 0x5f32bc);
    GAME_VAR(uint32_t, 0x5f32c0) = old_bc;

    FIELD(uint32_t, frame, 0x10) = old_c0;

    GAME_VAR(uint32_t, 0x5f32dc) = 0;
    GAME_VAR(uint32_t, 0x5f32d8) = 0;
    GAME_VAR(uint32_t, 0x5f32e4) = 0;
    GAME_VAR(uint32_t, 0x5f32e0) = 0;
    GAME_VAR(uint32_t, 0x5f32ec) = 0;
    GAME_VAR(uint32_t, 0x5f32e8) = 0;

    CALL_THIS(0x41e5d0, self + 0x47c);
    return CALL_THIS(0x44c320, self);
}
