#include "../decomp.h"

/* Processes a 3-word entry: depending on mode flags it looks up a record, posts events, and updates the entry's fields */
GAME_FN(0x593530, CDECLCALL, uint32_t, sub_593530, (uint16_t *p)) {
    uint32_t g = (uint32_t)GAME_VAR(uint8_t, Duel_Seats);
    uint32_t d = (g >> 1) & 3u;
    uint32_t w1 = (uint32_t)p[1];
    d >>= (w1 & 1u);
    if (d & 1u) {
        uint32_t w0 = (uint32_t)p[0];
        p[2] = (uint16_t)(p[2] & 0x1fffu);
        int32_t r = (int32_t)CALL(Cpu_PickCard, w1 & 1u, w0, 0);
        if (r >= 0) {
            uint32_t idx = (uint32_t)r * 4u;
            uint32_t e = *(uint32_t *)(uintptr_t)(Selection_Cards + idx);
            uint32_t ebp = (e >> 12) & 1u;
            uint32_t esi = ebp ? 0x8000u : 0u;
            uint32_t sel = ((e >> 12) & 1u) + ((e >> 24) & 0x7fu) * 2u;
            uint32_t low = (uint32_t)(*(uint16_t *)(uintptr_t)(Selection_Cards + idx)) & 0xfffu;
            uint32_t id = CALL(Card_Kind, low, sel, 0);
            CALL(Event_Post, esi | 0xdfu, id, sel, 0);
            esi |= 8u;
            CALL(Event_Post, esi, ebp, 0xeu, 0);
            uint32_t wlow = (uint32_t)(*(uint16_t *)(uintptr_t)(Selection_Cards + idx));
            CALL(sub_592a50, (uint32_t)(uintptr_t)p, wlow);
            uint32_t ehigh = (*(uint32_t *)(uintptr_t)(Selection_Cards + idx)) >> 16;
            CALL(sub_592a50, (uint32_t)(uintptr_t)p, ehigh);
        }
        return 1;
    }
    {
        uint32_t st = (uint32_t)GAME_VAR(uint8_t, Ask_TargetStep);
        if (st == 0) {
            uint32_t w0 = (uint32_t)p[0];
            p[2] = (uint16_t)(p[2] & 0x1fffu);
            uint32_t id = CALL(Card_Kind, w0);
            uint32_t res = CALL(Selection_Build, (uint32_t)p[1] & 1u, id, 0);
            if (res == 0) return 1;
            CALL(Dialog_SetText, 0x5eu);
        } else if (st == 1) {
            uint32_t id = CALL(Card_Kind, (uint32_t)p[0]);
            CALL(Selection_Open, (uint32_t)p[1] & 1u, 6u, id & 0xffffu, 0);
        } else {
            uint32_t t1 = CALL(Table_GetEntry);
            uint32_t d1 = *(uint32_t *)(uintptr_t)t1;
            uint32_t isi = (d1 >> 24) & 0x7fu;
            uint32_t t2 = CALL(Table_GetEntry);
            uint32_t d2 = *(uint32_t *)(uintptr_t)t2;
            uint32_t sel = ((d2 >> 12) & 1u) + isi * 2u;
            uint32_t t3 = CALL(Table_GetEntry);
            uint32_t low = (uint32_t)(*(uint16_t *)(uintptr_t)t3) & 0xfffu;
            uint32_t id = CALL(Card_Kind, low);
            uint32_t t4 = CALL(Table_GetEntry);
            uint32_t v4 = *(uint32_t *)(uintptr_t)t4;
            uint32_t ev1 = ((v4 >> 12) << 15) | 0xdfu;
            CALL(Event_Post, ev1, id, sel, 0);
            uint32_t t5 = CALL(Table_GetEntry);
            uint32_t v5 = *(uint32_t *)(uintptr_t)t5;
            uint32_t bit5 = (v5 >> 12) & 1u;
            uint32_t ev2 = (t5 & 0xffff0000u) | ((((uint32_t)p[1] << 15) & 0x8000u) | 8u);
            CALL(Event_Post, ev2, bit5, 0xeu, 0);
            uint32_t t6 = CALL(Table_GetEntry);
            uint32_t w6 = (uint32_t)(*(uint16_t *)(uintptr_t)t6);
            CALL(sub_592a50, (uint32_t)(uintptr_t)p, w6);
            uint32_t h6 = (*(uint32_t *)(uintptr_t)t6) >> 16;
            CALL(sub_592a50, (uint32_t)(uintptr_t)p, h6);
            return 1;
        }
    }
    {
        uint32_t al = (uint32_t)GAME_VAR(uint8_t, Ask_TargetStep);
        uint32_t x = (((al + 1u) & 0xffu) ^ al) & 0xffu;
        GAME_VAR(uint16_t, Ask_TargetStep) = (uint16_t)(GAME_VAR(uint16_t, Ask_TargetStep) ^ (uint16_t)x);
    }
    return 0;
}
