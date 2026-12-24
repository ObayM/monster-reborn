#include "../decomp.h"

static uint32_t Sar8_444cd0(uint32_t v) {
    uint32_t r = v >> 8;
    if (v & 0x80000000u) r |= 0xff000000u;
    return r;
}

static void AdvanceStage_444cd0(uint8_t *self) {
    uint32_t state = FIELD(uint32_t, self, 0x10);
    FIELD(uint32_t, self, 0x14) = 0;
    FIELD(uint32_t, self, 0x10) = state + 1u;
}

static int Predicate_444cd0(void) {
    uint32_t obj = GAME_VAR(uint32_t, 0x5f33e0);
    uint32_t vtbl = *(uint32_t *)obj;
    uint32_t r = CALL_THIS(*(uint32_t *)(vtbl + 0x2c), obj);
    if ((r & 0xffu) != 0) return 1;

    obj = GAME_VAR(uint32_t, 0x5f33bc);
    r = CALL_THIS(0x5664a0, obj, 6);
    return (r & 0xffu) != 0;
}

/* advances a staged palette/overlay animation */
GAME_FN(0x444cd0, THISCALL, void, sub_444cd0, (uint8_t *self, uint32_t arg)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t state;

    (void)arg;
    *(volatile uint32_t *)(frame + 4) = (uint32_t)(uintptr_t)self;

    state = FIELD(uint32_t, self, 0x10);
    if (state > 5u) return;

    switch (state) {
    case 0: {
        uint32_t idx = ((FIELD(uint32_t, self, 0x14) * 4u) - 0x80u) & 0x1ffu;
        uint32_t argval = *(uint32_t *)(frame + 0xc);
        uint32_t res = Sar8_444cd0(((const uint32_t *)0xa52ee8)[idx]);
        uint32_t nidx;

        CALL_THIS(0x444870, self, argval, 0u, res);

        nidx = FIELD(uint32_t, self, 0x14) + 1u;
        FIELD(uint32_t, self, 0x14) = nidx;
        if (nidx == 0x20u) AdvanceStage_444cd0(self);
        return;
    }

    case 1: {
        uint32_t target = *(uint32_t *)(frame + 0xc);
        uint32_t idx;

        CALL_THIS(0x444870, self, target, 0u, 0x100u);

        idx = FIELD(uint32_t, self, 0x14);
        if ((int32_t)idx < 0x20 && (idx & 4u) == 0u) {
            uint32_t obj = CALL_THIS(0x417f40, self + 0x1c, 0u);
            uint32_t vtbl = *(uint32_t *)obj;
            uint32_t *out_arg = (uint32_t *)(frame + 0xc);
            uint32_t *out_local = (uint32_t *)(frame + 4);
            uint32_t arg_after;
            uint32_t local_after;
            uint32_t x;
            uint32_t y;
            uint32_t code;

            CALL_THIS(*(uint32_t *)(vtbl + 0x38), obj, out_arg, out_local);

            arg_after = *(uint32_t *)(frame + 0xc);
            local_after = *(uint32_t *)(frame + 4);
            x = 0x190u - (uint32_t)((int32_t)arg_after / 2);
            y = 0x12cu - (uint32_t)((int32_t)local_after / 2);
            code = (uint32_t)GAME_VAR(uint8_t, 0x5f325b) - 1u;

            CALL_THIS(0x4446d0, self, target, code, x, y, 0x40u);
        }

        {
            uint32_t nidx = FIELD(uint32_t, self, 0x14) + 1u;
            FIELD(uint32_t, self, 0x14) = nidx;
            if ((int32_t)nidx < 0x20) return;
        }

        if (GAME_VAR(uint32_t, 0x5f3254) != 0u) {
            AdvanceStage_444cd0(self);
            return;
        }
        if (Predicate_444cd0()) {
            FIELD(uint8_t, self, 0x18) = 0;
        }
        return;
    }

    case 2: {
        uint32_t idx = FIELD(uint32_t, self, 0x14);
        uint32_t argval = *(uint32_t *)(frame + 0xc);
        uint32_t old;

        CALL_THIS(0x444870, self, argval, idx << 3, 0x100);

        old = FIELD(uint32_t, self, 0x14);
        FIELD(uint32_t, self, 0x14) = old + 1u;
        if (old == 0x20u) AdvanceStage_444cd0(self);
        return;
    }

    case 3: {
        uint32_t argval = *(uint32_t *)(frame + 0xc);

        CALL_THIS(0x444870, self, argval, 0x100, 0x100);

        if (!Predicate_444cd0()) return;
        if (GAME_VAR(uint32_t, 0x5f3254) == 1u) {
            AdvanceStage_444cd0(self);
            return;
        }
        FIELD(uint8_t, self, 0x18) = 0;
        return;
    }

    case 4: {
        uint32_t idx = (FIELD(uint32_t, self, 0x14) << 2) & 0x1ffu;
        uint32_t argval = *(uint32_t *)(frame + 0xc);
        uint32_t res = Sar8_444cd0(((const uint32_t *)0xa52ee8)[idx]);
        uint32_t nidx;

        CALL_THIS(0x444870, self, argval, 0x100, res);

        nidx = FIELD(uint32_t, self, 0x14) + 1u;
        FIELD(uint32_t, self, 0x14) = nidx;
        if (nidx == 0x20u) AdvanceStage_444cd0(self);
        return;
    }

    case 5:
        FIELD(uint8_t, self, 0x18) = 0;
        return;

    default:
        return;
    }
}
