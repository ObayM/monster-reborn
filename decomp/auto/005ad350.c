#include "../decomp.h"

GAME_FN(0x5ad350, THISCALL, uint32_t, Summon_StepItself, (uint32_t self)) {
    uint32_t sel = (GAME_VAR(uint16_t, Summon_State) >> 5) & 0x7f;
    switch (sel) {
    case 0: {
        uint32_t g80 = GAME_VAR(uint32_t, Summon_Target);
        if (g80 & 0x4000) {
            uint32_t arg = (g80 & 0xffff0000) | (uint32_t)GAME_VAR(uint16_t, Summon_Card);
            uint32_t id = CALL(Card_Kind, arg);
            g80 = GAME_VAR(uint32_t, Summon_Target);
            CALL(Event_Post, (g80 << 15) | 0xe6, id, 0, 5);
            g80 = GAME_VAR(uint32_t, Summon_Target);
        }
        if (g80 & 0x2000000) {
            uint32_t a1 = ((g80 >> 28) << 15) | 0x57;
            uint32_t a2 = (g80 >> 16) & 7;
            CALL(Event_Post, a1, a2, 0, 0);
            g80 = GAME_VAR(uint32_t, Summon_Target);
        }
        if (g80 & 0x4000000) {
            uint32_t a1 = ((g80 >> 29) << 15) | 0x57;
            uint32_t a2 = (g80 >> 19) & 7;
            CALL(Event_Post, a1, a2, 0, 0);
            g80 = GAME_VAR(uint32_t, Summon_Target);
        }
        if (g80 & 0x8000000) {
            uint32_t a1 = ((g80 >> 30) << 15) | 0x57;
            uint32_t a2 = (g80 >> 22) & 7;
            CALL(Event_Post, a1, a2, 0, 0);
            g80 = GAME_VAR(uint32_t, Summon_Target);
        }
        if (g80 & 0x2000000) {
            uint32_t a1 = (g80 >> 28) & 1;
            uint32_t a2 = (g80 >> 16) & 7;
            CALL(Place_Tribute, a1, a2);
            g80 = GAME_VAR(uint32_t, Summon_Target);
        }
        if (g80 & 0x4000000) {
            uint32_t a1 = (g80 >> 29) & 1;
            uint32_t a2 = (g80 >> 19) & 7;
            CALL(Place_Tribute, a1, a2);
            g80 = GAME_VAR(uint32_t, Summon_Target);
        }
        if (g80 & 0x8000000) {
            uint32_t a1 = (g80 >> 30) & 1;
            uint32_t a2 = (g80 >> 22) & 7;
            CALL(Place_Tribute, a1, a2);
        }
        {
            uint16_t st = GAME_VAR(uint16_t, Summon_State);
            uint32_t t = (((uint32_t)(st & 0xffe0) + 0x20) ^ st) & 0xfe0;
            GAME_VAR(uint16_t, Summon_State) = (uint16_t)(st ^ t);
        }
        return 0;
    }
    case 1: {
        uint32_t g80 = GAME_VAR(uint32_t, Summon_Target);
        uint32_t a4 = (((g80 >> 15) & 1) << 8) | ((g80 >> 14) & 1);
        uint32_t g88 = GAME_VAR(uint32_t, Summon_CardCopy);
        uint32_t a3 = ((g88 >> 12) & 1) + 2 * ((g88 >> 24) & 0x7f);
        uint32_t a2 = (((g80 >> 1) & 0x1f) << 8) | (g80 & 1);
        CALL(Event_Post, 0x70, a2, a3, a4);
        uint32_t r = CALL(Card_CanSummonItself, (uint32_t)GAME_VAR(uint16_t, Summon_Card));
        if (r != 0) {
            uint16_t st = GAME_VAR(uint16_t, Summon_State);
            GAME_VAR(uint16_t, Summon_State) = (uint16_t)((st & 0xf07f) | 0x60);
        } else {
            uint16_t st = GAME_VAR(uint16_t, Summon_State);
            GAME_VAR(uint16_t, Summon_State) = (uint16_t)((st & 0xf11f) | 0x100);
        }
        return 0;
    }
    case 3: case 4: case 5: case 6: case 7:
        return CALL(Summon_AskNegate, 0x22);
    case 8: {
        uint32_t g80 = GAME_VAR(uint32_t, Summon_Target);
        uint32_t idxNe = (g80 >> 1) & 0x1f;
        uint32_t bit0 = g80 & 1;
        uint32_t card = GAME_VAR(uint32_t, Place_Card + 4 * (idxNe * 36 + bit0 * 849));
        if ((card & 0xfff) == 0)
            return 1;
        uint32_t a3 = (card & 0xffff0000) | (uint32_t)GAME_VAR(uint16_t, Summon_How);
        CALL(Event_Post, (g80 << 15) | 0x92, idxNe, a3, 0);
        g80 = GAME_VAR(uint32_t, Summon_Target);
        if (g80 & 0x4000) {
            idxNe = (g80 >> 1) & 0x1f;
            bit0 = g80 & 1;
            uint32_t cb = (uint32_t)(((((g80 >> 15) & 1) << 4) | ((g80 >> 1) & 0xf)) << 1 | (g80 & 1));
            uint32_t old = self;
            uint32_t w = (cb << 8) | (old & 0xc0ff);
            card = GAME_VAR(uint32_t, Place_Card + 4 * (idxNe * 36 + bit0 * 849));
            uint32_t tmp = ((card >> 12) & 1) + 2 * ((card >> 24) & 0x7f);
            uint32_t x = (tmp ^ (w & 0xff)) & 0xff;
            w = (w ^ x) & 0xffff;
            uint32_t id = CALL(Card_Kind, (uint32_t)GAME_VAR(uint16_t, Summon_Card));
            id &= 0xffff;
            if (id == 0x4de || id == 0x5f6) {
                uint32_t cur80 = GAME_VAR(uint32_t, Summon_Target);
                uint32_t cur84 = GAME_VAR(uint16_t, Summon_Card);
                uint32_t a1 = ((((cur80 & 0x3e) | (cur80 << 16) | 0x1c40) << 15) | (cur84 & 0xffff));
                CALL(Effect_Queue, a1, w & 0xff, w & 0xffff);
            }
        }
        {
            uint16_t st = GAME_VAR(uint16_t, Summon_State);
            uint32_t t = (((uint32_t)(st & 0xffe0) + 0x20) ^ st) & 0xfe0;
            GAME_VAR(uint16_t, Summon_State) = (uint16_t)(st ^ t);
        }
        return 0;
    }
    default:
        return 1;
    }
}
