#include "../decomp.h"

static uint32_t Ent_5abd00(uint32_t g) {
    return GAME_VAR(uint32_t, Place_Card + (((((g >> 1) & 0x1f) * 0x24) + ((g & 1) * 0x351)) * 4));
}

static void StateAdvance_5abd00(void) {
    uint16_t ax = GAME_VAR(uint16_t, Summon_State);
    uint16_t cx = (uint16_t)(((uint32_t)ax & 0xffe0) + 0x20);
    cx ^= ax;
    cx &= 0xfe0;
    ax ^= cx;
    GAME_VAR(uint16_t, Summon_State) = ax;
}

GAME_FN(0x5abd00, THISCALL, uint32_t, Summon_StepNormal, (uint32_t ecx_in)) {
    uint16_t L = (uint16_t)ecx_in;
    uint32_t st = GAME_VAR(uint16_t, Summon_State);
    uint32_t sel = (st >> 5) & 0x7f;
    uint32_t g, e, id, a2, a3;

    if (sel > 8) return 1;

    switch (sel) {
    case 0:
        GAME_VAR(uint16_t, Summon_State) = (uint16_t)((st & 0xf03f) | 0x20);
        /* fallthrough */
    case 1:
        g = GAME_VAR(uint32_t, Summon_Target);
        if (g & 0x4000) {
            id = CALL(Card_Kind, GAME_VAR(uint16_t, Summon_Card));
            CALL(Event_Post, (GAME_VAR(uint32_t, Summon_Target) << 15) | 0xe6, id, 0,
                       ((g >> 0x1a) & 1) + ((g >> 0x19) & 1));
            g = GAME_VAR(uint32_t, Summon_Target);
        }
        if (g & 0x2000000) {
            CALL(Event_Post, ((g >> 0x1c) << 15) | 0x57, (g >> 0x10) & 7, 0, 0);
            g = GAME_VAR(uint32_t, Summon_Target);
        }
        if (g & 0x4000000) {
            CALL(Event_Post, ((g >> 0x1d) << 15) | 0x57, (g >> 0x13) & 7, 0, 0);
            g = GAME_VAR(uint32_t, Summon_Target);
        }
        if (g & 0x8000000) {
            CALL(Event_Post, ((g >> 0x1e) << 15) | 0x57, (g >> 0x16) & 7, 0, 0);
            g = GAME_VAR(uint32_t, Summon_Target);
        }
        if (g & 0x2000000) {
            CALL(Place_Tribute, (g >> 0x1c) & 1, (g >> 0x10) & 7);
            g = GAME_VAR(uint32_t, Summon_Target);
        }
        if (g & 0x4000000) {
            CALL(Place_Tribute, (g >> 0x1d) & 1, (g >> 0x13) & 7);
            g = GAME_VAR(uint32_t, Summon_Target);
        }
        if (g & 0x8000000) {
            CALL(Place_Tribute, (g >> 0x1e) & 1, (g >> 0x16) & 7);
            g = GAME_VAR(uint32_t, Summon_Target);
        }
        a3 = (((g >> 15) & 1) << 8) | ((g >> 14) & 1);
        a2 = ((((g >> 1) & 0x1f)) << 8) | ((g >> 6) & 0xff);
        id = CALL(Card_Kind, GAME_VAR(uint16_t, Summon_Card));
        CALL(Event_Post, (GAME_VAR(uint32_t, Summon_Target) << 15) | 0xce, id, a2, a3);
        StateAdvance_5abd00();
        return 0;
    case 2:
        g = GAME_VAR(uint32_t, Summon_Target);
        if (!(g & 0x4000)) {
            GAME_VAR(uint16_t, Summon_State) = (uint16_t)((st & 0xf15f) | 0x140);
            return 0;
        }
        id = CALL(Card_Kind, GAME_VAR(uint16_t, Summon_Card));
        CALL(Event_Post, (GAME_VAR(uint32_t, Summon_Target) << 15) | 0x6f, id, (g >> 1) & 0x1f, 0);
        st = GAME_VAR(uint16_t, Summon_State);
        GAME_VAR(uint16_t, Summon_State) = (uint16_t)((st & 0xf07f) | 0x60);
        return 0;
    case 3: case 4: case 5: case 6: case 7:
        return CALL(Summon_AskNegate, 0x20);
    }

    /* case 8 */
    g = GAME_VAR(uint32_t, Summon_Target);
    e = Ent_5abd00(g);
    if ((e & 0xfff) == 0) return 1;
    CALL(Event_Post, (g << 15) | 0x92, (g >> 1) & 0x1f,
               (e & 0xffff0000) | GAME_VAR(uint16_t, Summon_How), 0);
    g = GAME_VAR(uint32_t, Summon_Target);
    CALL(Field_RunJenis, g & 1, (g >> 1) & 0x1f);
    g = GAME_VAR(uint32_t, Summon_Target);
    if (!(g & 0x4000)) goto done;
    e = Ent_5abd00(g);
    if (CALL(Card_IsProhibited, GAME_VAR(uint16_t, Summon_Card),
                   ((e >> 12) & 1) + ((e >> 24) & 0x7f) * 2) != 0)
        goto done;
    {
        uint32_t s = GAME_VAR(uint32_t, Summon_Target);
        uint8_t b = (uint8_t)((((((s >> 15) & 1) << 4) | ((s >> 1) & 0xf))) << 1) | (uint8_t)(s & 1);
        uint32_t cx = ((uint32_t)b << 8) | ((uint32_t)L & 0xc0ff);
        uint32_t ev, al;
        L = (uint16_t)cx;
        ev = Ent_5abd00(s);
        al = (((ev >> 12) & 1) + ((ev >> 24) & 0x7f) * 2) ^ (L & 0xff);
        al &= 0xff;
        L = (uint16_t)(cx ^ al);
    }
    id = CALL(Card_Kind, GAME_VAR(uint16_t, Summon_Card)) & 0xffff;

    {
        int doA = 0, doB = 0, doS = 0;
        if (id > 0x462) {
            if (id == 0x4d8 || id == 0x4de || id == 0x534) doA = 1;
            else if (id == 0x585) doB = 1;
        } else if (id == 0x462) {
            doA = 1;
        } else if (id < 0x31d) {
            if (id == 0x31c) doS = 1;
            else if (id == 0x1f3 || id == 0x267) doA = 1;
        } else if (id == 0x455) {
            doA = 1;
        } else if (id == 0x45e) {
            doB = 1;
        }
        if (doS) {
            g = GAME_VAR(uint32_t, Summon_Target);
            if (!(g & 0x8000))
                CALL(Monster_SwitchPositionBy, g & 1, (g >> 1) & 0x1f, 0, 0, 0);
        } else if (doA) {
            g = GAME_VAR(uint32_t, Summon_Target);
            e = Ent_5abd00(g);
            CALL(Effect_Queue,
                       (((g & 0x3e) | (g << 16) | 0x1440) << 15) | GAME_VAR(uint16_t, Summon_Card),
                       ((e >> 12) & 1) + ((e >> 24) & 0x7f) * 2,
                       (uint32_t)L);
        } else if (doB) {
            g = GAME_VAR(uint32_t, Summon_Target);
            CALL(Event_ShowEffect, g & 1, (uint32_t)GAME_VAR(uint16_t, Summon_Card), (g >> 1) & 0x1f);
            g = GAME_VAR(uint32_t, Summon_Target);
            CALL(Place_Destroy, g & 1, (g >> 1) & 0x1f, 0, (uint32_t)GAME_VAR(uint16_t, Summon_Card));
        }
    }
done:
    StateAdvance_5abd00();
    return 0;
}
