#include "../decomp.h"

static uint32_t advance_state_5ac990(void) {
    uint16_t s = GAME_VAR(uint16_t, Summon_State);
    uint32_t t = (uint32_t)(s & 0xffe0) + 0x20u;
    t = ((uint32_t)(uint16_t)t ^ (uint32_t)s) & 0xfe0u;
    s = (uint16_t)(s ^ t);
    GAME_VAR(uint16_t, Summon_State) = s;
    return 0;
}

GAME_FN(0x5ac990, THISCALL, uint32_t, Summon_StepFlip, (uint32_t ecx_val)) {
    uint32_t slot = ecx_val & 0xffffu;
    uint32_t st = ((uint32_t)GAME_VAR(uint16_t, Summon_State) >> 5) & 0x7fu;
    switch (st) {
    case 0: {
        uint32_t r = CALL(Card_Kind, (uint32_t)GAME_VAR(uint16_t, Summon_Card));
        uint32_t v = GAME_VAR(uint32_t, Summon_Target);
        CALL(Event_Post, (v << 15) | 0xe6u, r, 0u, 3u);
        v = GAME_VAR(uint32_t, Summon_Target);
        uint32_t half = (v >> 1) & 0x1fu;
        uint32_t off = (v & 1u) * 0xd44u + half * 0x90u;
        if ((GAME_VAR(uint8_t, Place_Flags + off) & 1u) == 0) {
            CALL(Event_Post, (v << 15) | 0x80u, half, 1u, 2u);
            GAME_VAR(uint16_t, Summon_WasDefense) &= 0xff00;
        } else {
            CALL(Event_Post, (v << 15) | 0x7fu, half, 1u, 1u);
            GAME_VAR(uint16_t, Summon_WasDefense) = (uint16_t)((GAME_VAR(uint16_t, Summon_WasDefense) & 0xff01) | 1u);
        }
        return advance_state_5ac990();
    }
    case 1: {
        uint32_t card = (uint32_t)GAME_VAR(uint16_t, Summon_Card);
        uint32_t r1 = CALL(Card_IsToon, card);
        card = (uint32_t)GAME_VAR(uint16_t, Summon_Card);
        uint32_t n = (r1 != 0) ? 2u : 1u;
        uint32_t v = GAME_VAR(uint32_t, Summon_Target);
        uint32_t half = (v >> 1) & 0x1fu;
        uint32_t r2 = CALL(Card_Kind, card);
        uint32_t v2 = GAME_VAR(uint32_t, Summon_Target);
        CALL(Event_Post, (v2 << 15) | 0x6fu, r2, half, n);
        return advance_state_5ac990();
    }
    case 2: {
        uint32_t card = (uint32_t)GAME_VAR(uint16_t, Summon_Card);
        uint32_t r = CALL(Card_Level, card);
        if ((uint16_t)r < 3u) {
            int32_t r2 = (int32_t)CALL(Field_CountActiveBoth, 0x2aeu);
            if (r2 > 0) {
                uint32_t v = GAME_VAR(uint32_t, Summon_Target);
                CALL(Event_Post, (v << 15) | 0x1eu, 0x2aeu, 1u, 0u);
                uint32_t card2 = (uint32_t)GAME_VAR(uint16_t, Summon_Card);
                uint32_t v2 = GAME_VAR(uint32_t, Summon_Target);
                int32_t r3 = (int32_t)CALL(Field_CountActive, 1u - (v2 & 1u), 0x2aeu);
                uint32_t v3 = GAME_VAR(uint32_t, Summon_Target);
                CALL(Place_Destroy, v3 & 1u, (v3 >> 1) & 0x1fu, (r3 > 0) ? 1u : 0u, card2);
                return 1;
            }
        }
        return advance_state_5ac990();
    }
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
        return CALL(Summon_AskNegate, 0x21u);
    case 8: {
        uint32_t v = GAME_VAR(uint32_t, Summon_Target);
        uint32_t half = (v >> 1) & 0x1fu;
        uint32_t off = (v & 1u) * 0xd44u + half * 0x90u;
        if ((GAME_VAR(uint32_t, Place_Card + off) & 0xfffu) == 0)
            return 1;

        CALL(Event_Post, (v << 15) | 0x92u, half,
                   (uint32_t)GAME_VAR(uint16_t, Summon_How), 0u);

        v = GAME_VAR(uint32_t, Summon_Target);
        CALL(Place_ChangeFlag, v & 1u, (v >> 1) & 0x1fu, 0x11u, 1u);

        v = GAME_VAR(uint32_t, Summon_Target);
        CALL(Field_RunJenis, v & 1u, (v >> 1) & 0x1fu);

        v = GAME_VAR(uint32_t, Summon_Target);
        uint32_t hi = ((((v >> 15) & 1u) << 4) | ((v >> 1) & 0xfu));
        hi = ((hi << 1) | (v & 1u)) & 0xffu;
        uint32_t slot16 = ((slot & 0xc0ffu) | (hi << 8)) & 0xffffu;
        uint32_t bl = slot16 & 0xffu;

        off = (v & 1u) * 0xd44u + ((v >> 1) & 0x1fu) * 0x90u;
        uint32_t t = GAME_VAR(uint32_t, Place_Card + off);
        uint32_t e = ((((t >> 24) & 0x7fu) * 2u) + ((t >> 12) & 1u));
        e = (e ^ bl) & 0xffu;
        slot16 = (slot16 ^ e) & 0xffffu;

        uint32_t id = CALL(Card_Kind, (uint32_t)GAME_VAR(uint16_t, Summon_Card)) & 0xffffu;

        int doA = 0;
        if (id > 0x455u) {
            if (id == 0x462u || id == 0x4d8u || id == 0x4deu || id == 0x534u)
                doA = 1;
        } else if (id == 0x455u) {
            doA = 1;
        } else if (id > 0x267u) {
            if (id == 0x31cu) {
                uint32_t vv = GAME_VAR(uint32_t, Summon_Target);
                if ((vv & 0x8000u) == 0)
                    CALL(Monster_SwitchPositionBy, vv & 1u, (vv >> 1) & 0x1fu, 0u, 0u, 0u);
            }
        } else if (id == 0x267u) {
            doA = 1;
        } else if (id == 0x5eu) {
            if ((uint8_t)GAME_VAR(uint16_t, Summon_WasDefense) != 0)
                doA = 1;
        } else if (id == 0x1f3u) {
            doA = 1;
        }

        if (doA) {
            uint32_t vv = GAME_VAR(uint32_t, Summon_Target);
            uint32_t comb = (((vv & 0x3eu) | (vv << 16) | 0x1840u) << 15) |
                            (uint32_t)GAME_VAR(uint16_t, Summon_Card);
            CALL(Effect_Queue, comb, slot16 & 0xffu, slot16 & 0xffffu);
        }

        if (CALL(Card_HasFlipEffect, (uint32_t)GAME_VAR(uint16_t, Summon_Card), 0u) != 0) {
            uint32_t vv = GAME_VAR(uint32_t, Summon_Target);
            uint32_t comb = (((vv & 0x3eu) | (vv << 16) | 0x1840u) << 15) |
                            (uint32_t)GAME_VAR(uint16_t, Summon_Card);
            if (CALL(Effect_CanQueue, comb, slot16 & 0xffu, slot16 & 0xffffu) != 0) {
                uint32_t id2 = CALL(Card_Kind, (uint32_t)GAME_VAR(uint16_t, Summon_Card));
                uint32_t vv2 = GAME_VAR(uint32_t, Summon_Target);
                CALL(Event_Post, (vv2 << 15) | 0xadu, id2, 0u, 0u);
                CALL(Effect_Queue, comb, slot16 & 0xffu, slot16 & 0xffffu);
            }
        }
        return advance_state_5ac990();
    }
    default:
        return 1;
    }
}
