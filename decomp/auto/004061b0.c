#include "../decomp.h"

/* state-machine tick: waits for pending list entries, builds and appends an entry for the queued card, then advances the state */
GAME_FN(0x4061b0, CDECLCALL, void, sub_4061b0, (void)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t hi = (uint32_t)GAME_VAR(uint16_t, Event_Arg1);
    uint32_t arg0 = (GAME_VAR(uint32_t, Event_Current) & 0xffffu) >> 15;
    uint32_t local14 = CALL(Card_FromKind, hi) & 0xffffu;
    uint32_t state = GAME_VAR(uint32_t, Command_State) & 0x7fu;
    uint32_t a4 = GAME_VAR(uint32_t, Event_Arg2) & 0xffffu;
    uint32_t kind = (uint32_t)GAME_VAR(uint16_t, Event_Arg3);
    uint32_t buf16p = (uint32_t)(uintptr_t)(frame + 0x16);
    uint32_t ptr10 = (uint32_t)(uintptr_t)(frame + 0x10);
    uint32_t node = (uint32_t)(uintptr_t)(frame + 0x1c);
    uint32_t base, p, lst, o, v, r, e;

    *(volatile uint32_t *)(frame + 0x18) = local14;

    if (state == 0) {
        uint32_t c = GAME_VAR(uint32_t, Command_State);
        c ^= ((c + 1) ^ c) & 0x7fu;
        GAME_VAR(uint32_t, Command_State) = c;
    } else if (state != 1) {
        if (state != 2) return;
        base = GAME_VAR(uint32_t, 0x5f3280);
        p = FIELD(uint32_t, base, 0x132c);
        if (p != FIELD(uint32_t, base, 0x1330)) {
            do {
                uint32_t obj = FIELD(uint32_t, p, 4);
                uint32_t vtbl = FIELD(uint32_t, obj, 0);
                if ((uint8_t)CALL_THIS(FIELD(uint32_t, vtbl, 4), obj) != 0) return;
                p += 0x10;
            } while (p != FIELD(uint32_t, base, 0x1330));
        }
        GAME_VAR(uint32_t, Command_State) = GAME_VAR(uint32_t, Command_State) & 0xffffbfffu;
        return;
    }

    base = GAME_VAR(uint32_t, 0x5f3280);
    p = FIELD(uint32_t, base, 0x132c);
    *(volatile uint32_t *)(frame + 0x10) = base + 0x1330;
    if (p != FIELD(uint32_t, base, 0x1330)) {
        do {
            uint32_t obj = FIELD(uint32_t, p, 4);
            uint32_t vtbl = FIELD(uint32_t, obj, 0);
            if ((uint8_t)CALL_THIS(FIELD(uint32_t, vtbl, 4), obj) != 0) return;
            p += 0x10;
        } while (p != FIELD(uint32_t, base, 0x1330));
    }

    r = CALL(Slot_GetEntry, arg0, a4, 0);
    e = CALL(GetField24_418b50, r, buf16p);
    *(volatile uint16_t *)(frame + 0x10) = *(volatile uint16_t *)(uintptr_t)e;

    if (kind == 2) {
        o = CALL(new_54a1d0, 0x188);
        if (o != 0) {
            v = CALL(EffectSummonCtor_44fcc0, o, local14, ptr10);
        } else {
            v = 0;
        }
        base = GAME_VAR(uint32_t, 0x5f3280);
        lst = base + 0x1328;
        CALL(ListNode_Init_40c3b0, node, 0, 0);
        CALL(SharedRef_Set, node, v);
        CALL(Vec16_Insert_40c3e0, lst, FIELD(uint32_t, lst, 8), node);
        *(volatile uint32_t *)(frame + 0x1c) = 0x5da438;
        CALL(SharedRef_Release, node);
    } else {
        o = CALL(new_54a1d0, 0xb4);
        if (o != 0) {
            v = CALL(sub_44f630, o, local14, ptr10);
        } else {
            v = 0;
        }
        base = GAME_VAR(uint32_t, 0x5f3280);
        lst = base + 0x1328;
        CALL(ListNode_Init_40c3b0, node, 0, 0);
        {
            uint32_t vtbl = FIELD(uint32_t, node, 0);
            CALL_THIS(FIELD(uint32_t, vtbl, 4), node);
        }
        if (v != 0) {
            *(volatile uint32_t *)(frame + 0x20) = v;
            *(volatile uint32_t *)(frame + 0x28) = node;
            *(volatile uint32_t *)(frame + 0x24) = node;
        }
        CALL(Vec16_Insert_40c3e0, lst, FIELD(uint32_t, lst, 8), node);
        CALL(SharedRef_Dtor_40c240, node);
    }

    {
        uint32_t g = GAME_VAR(uint32_t, 0x5f3280) + 0x3c;
        uint32_t vtbl = FIELD(uint32_t, g, 0);
        CALL_THIS(FIELD(uint32_t, vtbl, 0x24), g, local14);
    }
    {
        uint32_t c = GAME_VAR(uint32_t, Command_State);
        c ^= ((c + 1) ^ c) & 0x7fu;
        GAME_VAR(uint32_t, Command_State) = c;
    }
}
