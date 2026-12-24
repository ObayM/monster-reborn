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

GAME_FN(0x57de30, CDECLCALL, uint32_t, sub_57de30, (TaskSlot *p)) {
    uint32_t edi;
    uint32_t d;
    uint32_t state;
    uint32_t r;

    edi = CALL_CDECL(0x5709d0, p->flags & 1, 0x60f);
    d = GAME_VAR(uint32_t, 0xa55c8c);
    if (((d & 0xffffu) >> 8) == 0) {
        uint32_t eax = (d & 0xffff0000u) | (uint32_t)p->flags;
        uint32_t ecx = ((uint32_t)(p->flags & 0xffu) >> 1) & 0x1fu;
        eax = (eax << 15) | 0x94u;
        CALL_CDECL(0x5b9170, eax, ecx, 0, 0);
        p->count = 0;
        r = CALL_CDECL(0x570bb0, p->flags & 1);
        if (r == 0) return 0xffffffffu;
        if (edi == 0) {
            uint32_t cid = CALL_CDECL(0x4022e0, (r & 0xffff0000u) | (uint32_t)p->id);
            uint32_t ok = CALL_CDECL(0x599e30, p->flags & 1, cid, 0);
            if (ok == 0) return 0xffffffffu;
            goto dispatch_b;
        }
        goto dispatch_a;
    }
    if (edi == 0) goto dispatch_b;

dispatch_a:
    state = (GAME_VAR(uint32_t, 0xa55c8c) & 0xffffu) >> 8;
    if (state == 0) {
        uint32_t cid = CALL_CDECL(0x402460, 0x60f);
        CALL_CDECL(0x578400, p->flags & 1, cid);
        CALL_CDECL(0x5bf800, 0x50);
        goto update_state;
    }
    if (state == 1) {
        uint32_t a, b, idx, v;
        if (CALL_CDECL(0x569d50, p->flags & 1) == 0) return 1;
        if ((GAME_VAR(uint32_t, 0xa54e54) & 0x102u) != 0 && p->count != 0) return 1;
        CALL_CDECL(0x5929d0);
        if (CALL_CDECL(0x5aa440, 0xf0) == 0) return 0;
        a = GAME_VAR(uint32_t, 0xa55044) & 1u;
        b = GAME_VAR(uint32_t, 0xa5504c);
        idx = a * 0x351u + b * 0x24u;
        v = *(uint32_t *)(uintptr_t)(0xa55d74u + idx * 4u);
        if ((v & 0xfffu) == 0) return 0;
        if (CALL_CDECL(0x5aa480) == 0) return 0;
        CALL_CDECL(0x577950, (uint32_t)(uintptr_t)p,
                   GAME_VAR(uint32_t, 0xa55044), GAME_VAR(uint32_t, 0xa5504c), 0);
        p->count = (uint16_t)(p->count + 1);
        if (p->count != 3) return 0;
        return 1;
    }
    return 1;

dispatch_b:
    state = (GAME_VAR(uint32_t, 0xa55c8c) & 0xffffu) >> 8;
    if (state == 0) {
        CALL_CDECL(0x5bf800, 0x56);
        goto update_state;
    }
    if (state == 1) {
        uint32_t id = CALL_CDECL(0x4022e0, (uint32_t)p->id);
        id &= 0xffffu;
        CALL_CDECL(0x40c940, p->flags & 1, 0x1a, id, 0);
        goto update_state;
    }
    if (state == 2) {
        uint16_t cnt = GAME_VAR(uint16_t, 0xa558b4);
        if (cnt != 0) {
            uint32_t i = 0;
            do {
                uint32_t v;
                i = i + 1;
                v = CALL_CDECL(0x40cd00, i);
                CALL_CDECL(0x575fe0, p->flags & 1, v, 0);
                cnt = GAME_VAR(uint16_t, 0xa558b4);
                if (!((int32_t)i < (int32_t)(uint32_t)cnt)) break;
            } while (1);
        }
        p->count = cnt;
        goto update_state;
    }
    return 1;

update_state:
    {
        uint32_t dd = GAME_VAR(uint32_t, 0xa55c8c);
        uint32_t nl = (((dd & 0xff00u) + 0x100u) ^ (dd & 0xffu)) & 0xffffu;
        GAME_VAR(uint16_t, 0xa55c8c) = (uint16_t)nl;
    }
    return 0;
}
