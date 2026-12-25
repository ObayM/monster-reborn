#include "../decomp.h"

typedef struct Entry20 {
    uint16_t f0;        /* 0x00 */
    uint16_t f1;        /* 0x02 */
    uint16_t f2;        /* 0x04 */
    uint16_t rest[7];   /* 0x06 */
} Entry20;
_Static_assert(offsetof(Entry20, f0) == 0 && offsetof(Entry20, f1) == 2 && offsetof(Entry20, f2) == 4, "Entry20");
_Static_assert(sizeof(Entry20) == 20, "Entry20 size");

static void advance_state_low(uint32_t add) {
    uint16_t st = GAME_VAR(uint16_t, Chain_BuildState);
    uint32_t al = (uint32_t)(st & 0xffu);
    uint32_t delta = (((al & 0xfeu) + add) ^ al) & 0xfeu;
    GAME_VAR(uint16_t, Chain_BuildState) = (uint16_t)((uint32_t)st ^ delta);
}

GAME_FN(0x5bafd0, THISCALL, uint32_t, Chain_Build, (uint32_t ecx_in)) {
    uint16_t state0 = GAME_VAR(uint16_t, Chain_BuildState);
    uint32_t idx = (uint32_t)(state0 >> 8);
    Entry20 *entry_cur = (Entry20 *)(uintptr_t)(Chain_Links + idx * 20u);
    Entry20 *entry_prev = (state0 & 0xff00u) ? (Entry20 *)(uintptr_t)(0xa55b2cu + idx * 20u) : (Entry20 *)0;
    uint16_t count0 = GAME_VAR(uint16_t, Chain_Count);
    Entry20 *entry_last = (Entry20 *)(uintptr_t)(0xa55b2cu + (uint32_t)count0 * 20u);

    uint8_t packet[0x54];
    uint8_t localbuf[0x28];

    uint32_t r, val, i, cnt, n, plen, case1_hi;
    uint16_t f1, f2, tmp;
    Entry20 *p;

    if (count0 == 0) {
        GAME_VAR(uint16_t, Chain_ResolveState) = (uint16_t)(GAME_VAR(uint16_t, Chain_ResolveState) & 0xfffeu);
        GAME_VAR(uint32_t, Trigger_State) = GAME_VAR(uint32_t, Trigger_State) & 0xffff7fffu;
        GAME_VAR(uint16_t, Chain_BuildState) = (uint16_t)(state0 & 0xfffeu);
        return 1;
    }

    val = ((uint32_t)state0 >> 1) & 0x7fu;
    if (val > 0x0eu) goto L_default;
    switch (val) {
    case 0:  goto L_case0;
    case 1:  case1_hi = ecx_in & 0xffff0000u; goto L_case1;
    case 2:  goto L_case2;
    case 3:  goto L_case3;
    case 4:  goto L_case4;
    case 5:  goto L_case5;
    case 6:  goto L_case6;
    case 7:  goto L_case7;
    case 8:  goto L_case8;
    case 9:  goto L_case9;
    case 10: goto L_case10;
    case 11: goto L_case11_check;
    case 12: goto L_case12;
    case 13: goto L_case13;
    case 14: goto L_case14;
    default: goto L_default;
    }

L_case0:
    GAME_VAR(uint32_t, Trigger_State) = GAME_VAR(uint32_t, Trigger_State) | 0x8000u;
    GAME_VAR(uint16_t, Chain_BuildState) = (uint16_t)(state0 & 0x00ffu);
    if (CALL(Duel_CheckWin) != 0) return 1;
    if ((GAME_VAR(uint8_t, Duel_Phase) & 0x10u) != 0) {
        val = GAME_VAR(uint32_t, Trigger_State);
        n = (val >> 8) & 0x7fu;
        packet[0] = (uint8_t)n;
        plen = 1;
        for (i = 0; i < n; ++i) {
            packet[plen] = GAME_VAR(uint8_t, Trigger_Kinds + i);
            ++plen;
            val = GAME_VAR(uint32_t, Trigger_Places + i * 4u);
            packet[plen + 0] = (uint8_t)(val);
            packet[plen + 1] = (uint8_t)(val >> 8);
            packet[plen + 2] = (uint8_t)(val >> 16);
            packet[plen + 3] = (uint8_t)(val >> 24);
            plen += 4;
        }
        CALL(Net_Send, 0xf059u, (uint32_t)(uintptr_t)packet, plen);
    }
    advance_state_low(2);
    case1_hi = 0;
    goto L_case1;

L_case1:
    f2 = entry_cur->f2;
    f1 = entry_cur->f1;
    CALL(Event_ShowEffectAt,
               (uint32_t)(f1 & 1u),
               (uint32_t)((f1 >> 1) & 0x1fu),
               case1_hi | (uint32_t)entry_cur->f0,
               (uint32_t)((f2 >> 5) & 0xffu));
    val = GAME_VAR(uint32_t, Pending_Questions);
    GAME_VAR(uint16_t, Ask_CostStep) = (uint16_t)(GAME_VAR(uint16_t, Ask_CostStep) & 0x00ffu);
    val &= 0xfffaffffu;
    GAME_VAR(uint16_t, Ask_TargetStep) = (uint16_t)(GAME_VAR(uint16_t, Ask_TargetStep) & 0xff00u);
    GAME_VAR(uint32_t, Pending_Questions) = val;
    goto L_adv2_ret;

L_case2:
    r = CALL(Effect_Find, (uint32_t)entry_cur->f0);
    f1 = entry_cur->f1;
    if ((f1 & 0x8000u) != 0u ||
        (int32_t)r == -1 ||
        GAME_VAR(uint32_t, Effect_CostFn + r * 24u) == 0u) {
        entry_cur->f1 = (uint16_t)(f1 | 0x8000u);
        advance_state_low(4);
        return 1;
    }
    if (CALL(Chain_IsTheirs, (uint32_t)(uintptr_t)entry_cur) != 0) {
        CALL(MemCopy, (uint32_t)(uintptr_t)localbuf, (uint32_t)(uintptr_t)entry_cur, 0x14u);
        val = 0x14u;
        if (entry_prev != (Entry20 *)0) {
            CALL(MemCopy, (uint32_t)(uintptr_t)(localbuf + 0x14), (uint32_t)(uintptr_t)entry_prev, 0x14u);
            val = 0x28u;
        }
        CALL(Net_Send, 0xf091u, (uint32_t)(uintptr_t)localbuf, val);
    }
    advance_state_low(2);
    GAME_VAR(uint16_t, Ask_TargetStep) = (uint16_t)(GAME_VAR(uint16_t, Ask_TargetStep) & 0x00ffu);
    goto L_case3;

L_case3:
    r = CALL(Chain_IsTheirs, (uint32_t)(uintptr_t)entry_cur);
    if (r == 0) {
        r = CALL(Effect_AskCost, (uint32_t)(uintptr_t)entry_cur, (uint32_t)(uintptr_t)entry_prev);
        if (r != 0) {
            f1 = entry_cur->f1;
            entry_cur->f1 = (uint16_t)((f1 & 0x7fffu) | (((int32_t)r > 0) ? 0x8000u : 0u));
            GAME_VAR(uint32_t, Pending_Questions) = GAME_VAR(uint32_t, Pending_Questions) | 0x40000u;
        }
    }
    if ((GAME_VAR(uint32_t, Pending_Questions) & 0x40000u) == 0u) return 1;
    if ((entry_cur->f1 & 0x8000u) == 0u) goto L_ret_3b5;
    goto L_adv2_ret;

L_case4:
    r = CALL(Effect_Find, (uint32_t)entry_cur->f0);
    f2 = entry_cur->f2;
    if ((f2 & 1u) != 0u ||
        (int32_t)r == -1 ||
        GAME_VAR(uint32_t, Effect_AskFn + r * 24u) == 0u) {
        entry_cur->f2 = (uint16_t)(f2 | 1u);
        advance_state_low(4);
        return 1;
    }
    if (CALL(Chain_IsTheirs, (uint32_t)(uintptr_t)entry_cur) != 0) {
        CALL(MemCopy, (uint32_t)(uintptr_t)localbuf, (uint32_t)(uintptr_t)entry_cur, 0x14u);
        val = 0x14u;
        if (entry_prev != (Entry20 *)0) {
            CALL(MemCopy, (uint32_t)(uintptr_t)(localbuf + 0x14), (uint32_t)(uintptr_t)entry_prev, 0x14u);
            val = 0x28u;
        }
        CALL(Net_Send, 0xf081u, (uint32_t)(uintptr_t)localbuf, val);
    }
    advance_state_low(2);
    GAME_VAR(uint16_t, Ask_TargetStep) = (uint16_t)(GAME_VAR(uint16_t, Ask_TargetStep) & 0x00ffu);
    goto L_case5;

L_case5:
    r = CALL(Chain_IsTheirs, (uint32_t)(uintptr_t)entry_cur);
    if (r == 0) {
        r = CALL(Effect_AskTarget, (uint32_t)(uintptr_t)entry_cur, (uint32_t)(uintptr_t)entry_prev);
        if (r != 0) {
            f2 = entry_cur->f2;
            entry_cur->f2 = (uint16_t)((f2 & 0xfffeu) | (((int32_t)r > 0) ? 1u : 0u));
            GAME_VAR(uint32_t, Pending_Questions) = GAME_VAR(uint32_t, Pending_Questions) | 0x10000u;
        }
    }
    if ((GAME_VAR(uint32_t, Pending_Questions) & 0x10000u) == 0u) return 1;
    if ((entry_cur->f2 & 1u) == 0u) goto L_ret_3b5;
    goto L_adv2_ret;

L_case6:
    f1 = entry_cur->f1;
    if ((f1 & 0x8000u) != 0u && (entry_cur->f2 & 1u) != 0u) {
        tmp = GAME_VAR(uint16_t, Chain_BuildState);
        tmp = (uint16_t)((((uint32_t)(tmp & 0xff00u) + 0x100u) ^ (uint32_t)(tmp & 0x00ffu)) & 0xffffu);
        GAME_VAR(uint16_t, Chain_BuildState) = tmp;
        goto L_case6_check;
    }

    if ((f1 & 0x3eu) <= 0x14u) {
        CALL(Place_ChangeFlag,
                   (uint32_t)(f1 & 1u),
                   (uint32_t)((f1 >> 1) & 0x1fu),
                   1u,
                   0u);
    }

    tmp = (uint16_t)(GAME_VAR(uint16_t, Chain_Count) - 1u);
    GAME_VAR(uint16_t, Chain_Count) = tmp;
    if (tmp == 0) {
        if ((GAME_VAR(uint32_t, Trigger_State) & 0x7f00u) != 0u) {
            f2 = GAME_VAR(uint16_t, Chain_AskState);
            GAME_VAR(uint16_t, Chain_AskState) = (uint16_t)((f2 & 0xbfffu) | 0x2000u);
        }
    }

    tmp = GAME_VAR(uint16_t, Chain_BuildState);
    i = (uint32_t)(tmp >> 8);
    cnt = GAME_VAR(uint16_t, Chain_Count);
    while ((int32_t)i < (int32_t)cnt) {
        p = (Entry20 *)(uintptr_t)(Chain_Links + i * 20u);
        CALL(MemCopy, (uint32_t)(uintptr_t)p, (uint32_t)(uintptr_t)(p + 1), 0x14u);
        cnt = GAME_VAR(uint16_t, Chain_Count);
        ++i;
    }

L_case6_check:
    tmp = (uint16_t)((GAME_VAR(uint16_t, Chain_BuildState) >> 8) & 0xffu);
    if ((uint32_t)tmp < (uint32_t)GAME_VAR(uint16_t, Chain_Count)) goto L_ret_686;
    advance_state_low(2);
    goto L_case7;

L_case7:
    if (CALL(Field_Settle) != 0) return 1;
    if (CALL(Duel_CheckWin) != 0) return 1;
    if ((uint32_t)GAME_VAR(uint16_t, Chain_Count) >= 2u) goto L_adv2_ret;
    tmp = GAME_VAR(uint16_t, Chain_BuildState);
    GAME_VAR(uint16_t, Chain_BuildState) = (uint16_t)((tmp & 0xff17u) | 0x0016u);
    return 1;

L_case8:
    CALL(Chain_ShowLinks, 0xa55b40u, 0u);
    goto L_adv2_ret;

L_case9:
    if (CALL(Windows_AreIdle) == 0) return 1;
    goto L_adv2_ret;

L_case10:
    advance_state_low(2);
    goto L_case11_check;

L_case11_check:
    if ((uint32_t)GAME_VAR(uint16_t, Chain_Count) >= 0x10u) goto L_default;
    r = CALL(Player_HasChainable,
                   (uint32_t)(uintptr_t)entry_last,
                   1u - (uint32_t)(entry_last->f1 & 1u));
    if (r == 0) {
        advance_state_low(2);
    } else {
        GAME_VAR(uint16_t, Chain_AskState) = (uint16_t)(GAME_VAR(uint16_t, Chain_AskState) & 0xbfe0u);
    }
    advance_state_low(2);
    return 1;

L_case12:
    val = 1u - (uint32_t)(entry_last->f1 & 1u);
    goto L_call_aab0;

L_case13:
    r = CALL(Player_HasChainable,
                   (uint32_t)(uintptr_t)entry_last,
                   (uint32_t)(entry_last->f1 & 1u));
    if (r == 0) {
        advance_state_low(2);
    } else {
        GAME_VAR(uint16_t, Chain_AskState) = (uint16_t)(GAME_VAR(uint16_t, Chain_AskState) & 0xbfe0u);
    }
    advance_state_low(2);
    return 1;

L_case14:
    val = (uint32_t)(entry_last->f1 & 1u);
    goto L_call_aab0;

L_call_aab0:
    if (CALL(Chain_AskPlayer, (uint32_t)(uintptr_t)entry_last, val) == 0) return 1;
    if ((GAME_VAR(uint16_t, Chain_AskState) & 0x4000u) != 0u) goto L_ret_686;
    goto L_adv2_ret;

L_ret_3b5:
    tmp = GAME_VAR(uint16_t, Chain_BuildState);
    GAME_VAR(uint16_t, Chain_BuildState) = (uint16_t)((tmp & 0xff0du) | 0x000cu);
    return 1;

L_ret_686:
    tmp = GAME_VAR(uint16_t, Chain_BuildState);
    GAME_VAR(uint16_t, Chain_BuildState) = (uint16_t)((tmp & 0xff03u) | 0x0002u);
    return 1;

L_adv2_ret:
    advance_state_low(2);
    return 1;

L_default:
    GAME_VAR(uint32_t, Trigger_State) = GAME_VAR(uint32_t, Trigger_State) & 0xffff00ffu;
    GAME_VAR(uint16_t, Chain_AskState) = (uint16_t)(GAME_VAR(uint16_t, Chain_AskState) & 0xdfffu);
    GAME_VAR(uint16_t, Chain_BuildState) = (uint16_t)(GAME_VAR(uint16_t, Chain_BuildState) & 0xfffeu);
    tmp = GAME_VAR(uint16_t, Chain_Count);
    GAME_VAR(uint16_t, Chain_ResolveState) = 1u;
    GAME_VAR(uint16_t, Chain_Length) = tmp;
    return 1;
}
