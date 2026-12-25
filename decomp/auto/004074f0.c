#include "../decomp.h"

/* state-machine step: dispatch on mode, scan pending objects or resolve a card zone record */
GAME_FN(0x4074f0, CDECLCALL, void, sub_4074f0, (void)) {
    uint32_t state = GAME_VAR(uint32_t, Command_State);
    uint32_t local8 = (GAME_VAR(uint32_t, Event_Current) & 0xffffu) >> 15;
    uint32_t u7 = (uint32_t)GAME_VAR(uint16_t, Event_Arg1);
    uint32_t u11 = GAME_VAR(uint32_t, Event_Arg2) & 0xffffu;
    uint32_t mode = state & 0x7fu;

    if (mode > 3u) {
        GAME_VAR(uint32_t, Command_State) = state & 0xffffbfffu;
        return;
    }

    if (mode == 0u || mode == 2u) {
        uint32_t base = GAME_VAR(uint32_t, 0x5f3404);
        uint32_t cur = *(uint32_t *)(uintptr_t)(base + 8);
        uint32_t end = *(uint32_t *)(uintptr_t)(base + 0x0c);
        uint32_t st = state;

        if (cur != end) {
            do {
                uint32_t obj = *(uint32_t *)(uintptr_t)(cur + 4);
                uint32_t vtbl = *(uint32_t *)(uintptr_t)obj;
                uint32_t fn = *(uint32_t *)(uintptr_t)(vtbl + 4);
                if ((CALL_THIS(fn, obj) & 0xffu) != 0)
                    return;
                end = *(uint32_t *)(uintptr_t)(base + 0x0c);
                cur += 0x10;
            } while (cur != end);
            st = GAME_VAR(uint32_t, Command_State);
        }

        st = st ^ (((st + 1) ^ st) & 0x7fu);
        GAME_VAR(uint32_t, Command_State) = st;
        return;
    }

    if (mode == 1u) {
        uint32_t byte;
        uint32_t w;
        uint32_t st;

        byte = *(uint8_t *)(uintptr_t)(Place_Flags + u7 * 0x90u + (local8 & 1u) * 0xd44u);
        w = (((byte << 8) | (u7 & 0xffu)) << 6) | (local8 & 1u);
        (void)w;
        (void)CALL(sub_486cc0, local8, u7);
        st = GAME_VAR(uint32_t, Command_State);
        st = (st ^ (((st + 1) ^ st) & 0x7fu)) & 0xffffc07fu;
        GAME_VAR(uint32_t, Command_State) = st;
        return;
    }

    {
        uint32_t *p;
        uint32_t v, v2;
        uint32_t id1, id2, do_or;
        uint32_t rec, l8;
        uint16_t tableword;
        uint32_t local4_w, lc_orig, t, flag, lc, l4, lc16, p3, r1, r2;
        uint32_t orig4, local4_slot, st;

        p = (uint32_t *)(uintptr_t)CALL(Card_At, local8, u7, 0);
        v = *p;
        v2 = v & 0xff1fffffu;
        *p = v2;

        if (local8 == ((v2 >> 12) & 1u) && (int32_t)u7 < 5 && u11 == 0) {
            id1 = CALL(Card_Kind, v2 & 0xfffu) & 0xffffu;
            do_or = 0;
            if (id1 < 0x780u) {
                do_or = 1;
            } else {
                id2 = CALL(Card_Kind, (*p) & 0xfffu) & 0xffffu;
                if (id2 > 0x783u)
                    do_or = 1;
            }
            if (do_or) {
                *(uint32_t *)(uintptr_t)(Player_State + (local8 & 1u) * 0xd44u) |= 0x1000000u;
            }
        }

        (void)CALL(Card_Copy, (uint32_t *)0xa558b0, p);

        l8 = local8 & 1u;
        tableword = *(uint16_t *)(uintptr_t)(Place_Flags + u7 * 0x90u + l8 * 0xd44u);
        local4_w = (((((uint32_t)tableword << 13) & 0xffffu) | (u7 & 0x1fu)) << 1) | l8;
        rec = GAME_VAR(uint32_t, Card_Moving);
        lc_orig = ORIG_STACK(uint32_t, 0x0c);
        t = (((rec >> 12) ^ (lc_orig & 0xffu)) & 1u) ^ lc_orig;
        t &= 0xc041u;
        flag = (u11 != 0) ? 0x5eu : 0x5cu;
        t |= flag;
        lc = (lc_orig & 0xffff0000u) | (t & 0xffffu);

        l4 = local4_w & 0xffffu;
        (void)CALL(Card_TakeAway, l4 & 1u, (l4 >> 1) & 0x1fu, (l4 >> 6) & 0xffu);

        lc16 = lc & 0xffffu;
        p3 = (u11 != 0) ? 0u : ((lc >> 6) & 0xffu);
        (void)CALL(Card_PutAt, lc16 & 1u, (lc16 >> 1) & 0x1fu, p3, (uint32_t *)0xa558b0);

        r1 = CALL(Card_IsInDefense, lc16 & 1u, (lc16 >> 1) & 0x1fu, (lc16 >> 6) & 0xffu);
        lc = (lc & 0xffff0000u) | ((lc & 0xbfffu) | ((r1 & 1u) << 14));

        lc16 = lc & 0xffffu;
        r2 = CALL(Card_IsFaceUp, lc16 & 1u, (lc16 >> 1) & 0x1fu, (lc16 >> 6) & 0xffu);
        lc = (lc & 0xffff0000u) | ((lc & 0x7fffu) | ((r2 & 1u) << 15));

        orig4 = ORIG_STACK(uint32_t, 0x14);
        local4_slot = (orig4 & 0xffff0000u) | l4;

        (void)CALL(sub_40ce10, GAME_VAR(uint32_t, Card_Moving) & 0xfffu,
                         &local4_slot, &lc);

        st = GAME_VAR(uint32_t, Command_State);
        st = st ^ (((st + 1) ^ st) & 0x7fu);
        GAME_VAR(uint32_t, Command_State) = st;
    }
}
