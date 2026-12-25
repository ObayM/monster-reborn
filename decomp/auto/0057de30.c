#include "../decomp.h"

/* Handles one step of a scripted event/selection state machine for a card task slot */
typedef struct TaskSlot {
    uint16_t id;     /* 0x00 */
    uint16_t flags;  /* 0x02 */
    uint16_t f4;     /* 0x04 */
    uint16_t count;  /* 0x06 */
} TaskSlot;
_Static_assert(offsetof(TaskSlot, id) == 0 && offsetof(TaskSlot, flags) == 2 &&
               offsetof(TaskSlot, f4) == 4 && offsetof(TaskSlot, count) == 6, "TaskSlot");

GAME_FN(0x57de30, CDECLCALL, uint32_t, Cost_Bazoo, (TaskSlot *p)) {
    uint32_t edi;
    uint32_t d;
    uint32_t state;
    uint32_t r;

    edi = CALL(Player_HasMark, p->flags & 1, 0x60f);
    d = GAME_VAR(uint32_t, Ask_CostStep);
    if (((d & 0xffffu) >> 8) == 0) {
        uint32_t eax = (d & 0xffff0000u) | (uint32_t)p->flags;
        uint32_t ecx = ((uint32_t)(p->flags & 0xffu) >> 1) & 0x1fu;
        eax = (eax << 15) | 0x94u;
        CALL(Event_Post, eax, ecx, 0, 0);
        p->count = 0;
        r = CALL(Player_CanBanishGrave, p->flags & 1);
        if (r == 0) return 0xffffffffu;
        if (edi == 0) {
            uint32_t cid = CALL(Card_Kind, (r & 0xffff0000u) | (uint32_t)p->id);
            uint32_t ok = CALL(Selection_Build, p->flags & 1, cid, 0);
            if (ok == 0) return 0xffffffffu;
            goto dispatch_b;
        }
        goto dispatch_a;
    }
    if (edi == 0) goto dispatch_b;

dispatch_a:
    state = (GAME_VAR(uint32_t, Ask_CostStep) & 0xffffu) >> 8;
    if (state == 0) {
        uint32_t cid = CALL(Card_FromKind, 0x60f);
        CALL(Event_ShowCard, p->flags & 1, cid);
        CALL(Dialog_SetText, 0x50);
        goto update_state;
    }
    if (state == 1) {
        uint32_t a, b, idx, v;
        if (CALL(Field_CountMonsters, p->flags & 1) == 0) return 1;
        if ((GAME_VAR(uint32_t, Input_Pressed) & 0x102u) != 0 && p->count != 0) return 1;
        CALL(Hint_WrongTarget);
        if (CALL(Pick_ClickedOn, 0xf0) == 0) return 0;
        a = GAME_VAR(uint32_t, Cursor_Player) & 1u;
        b = GAME_VAR(uint32_t, Cursor_Index);
        idx = a * 0x351u + b * 0x24u;
        v = *(uint32_t *)(uintptr_t)(Place_Card + idx * 4u);
        if ((v & 0xfffu) == 0) return 0;
        if (CALL(Pick_IsConfirmed) == 0) return 0;
        CALL(Place_BanishBy, (uint32_t)(uintptr_t)p,
                   GAME_VAR(uint32_t, Cursor_Player), GAME_VAR(uint32_t, Cursor_Index), 0);
        p->count = (uint16_t)(p->count + 1);
        if (p->count != 3) return 0;
        return 1;
    }
    return 1;

dispatch_b:
    state = (GAME_VAR(uint32_t, Ask_CostStep) & 0xffffu) >> 8;
    if (state == 0) {
        CALL(Dialog_SetText, 0x56);
        goto update_state;
    }
    if (state == 1) {
        uint32_t id = CALL(Card_Kind, (uint32_t)p->id);
        id &= 0xffffu;
        CALL(Selection_Open, p->flags & 1, 0x1a, id, 0);
        goto update_state;
    }
    if (state == 2) {
        uint16_t cnt = GAME_VAR(uint16_t, Dialog_Answer);
        if (cnt != 0) {
            uint32_t i = 0;
            do {
                uint32_t v;
                i = i + 1;
                v = CALL(sub_40cd00, i);
                CALL(Grave_Banish, p->flags & 1, v, 0);
                cnt = GAME_VAR(uint16_t, Dialog_Answer);
                if (!((int32_t)i < (int32_t)(uint32_t)cnt)) break;
            } while (1);
        }
        p->count = cnt;
        goto update_state;
    }
    return 1;

update_state:
    {
        uint32_t dd = GAME_VAR(uint32_t, Ask_CostStep);
        uint32_t nl = (((dd & 0xff00u) + 0x100u) ^ (dd & 0xffu)) & 0xffffu;
        GAME_VAR(uint16_t, Ask_CostStep) = (uint16_t)nl;
    }
    return 0;
}
