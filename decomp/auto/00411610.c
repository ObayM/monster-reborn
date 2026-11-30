#include "../decomp.h"

typedef struct RefNode RefNode;
struct RefNode {
    uint32_t vtbl;   /* 0x00 */
    uint32_t obj;    /* 0x04 */
    RefNode *next;   /* 0x08 */
    RefNode *prev;   /* 0x0c */
};
_Static_assert(offsetof(RefNode, obj) == 4 && offsetof(RefNode, next) == 8 && offsetof(RefNode, prev) == 0xc, "RefNode");

/* assigns a by-value ref-list node (passed on the stack) into the node at this+0x70, then releases/destroys the passed node */
GAME_FN(0x411610, THISCALL, void, RefNode_Assign_411610, (uint32_t self, uint32_t p1, uint32_t p2, uint32_t p3, uint32_t p4)) {
    RefNode *s = (RefNode *)&p1;
    RefNode *esi = (RefNode *)(self + 0x70);
    uint32_t eax, ecx;

    if (esi != s) {
        CALL_THIS(((uint32_t *)esi->vtbl)[1], esi);
        ecx = (uint32_t)s->next;
        if (ecx != 0) {
            esi->next = s;
            eax = (uint32_t)s->prev;
            esi->prev = (RefNode *)eax;
            ((RefNode *)eax)->next = esi;
            ecx = (uint32_t)s->next;
            s->prev = esi;
        }
        esi->obj = s->obj;
        eax = s->obj;
    } else {
        eax = s->obj;
        ecx = (uint32_t)s->next;
    }

    s->vtbl = 0x5da680;
    if (ecx == 0) {
        return;
    }
    if (ecx != (uint32_t)s) {
        RefNode *c = (RefNode *)ecx;
        c->prev = s->prev;
        s->prev->next = s->next;
        return;
    }
    {
        uint32_t edi = eax;
        uint32_t node30, node1c, node4;
        if (edi == 0) {
            return;
        }
        node30 = edi + 0x30;
        while (FIELD(uint32_t, node30, 0x2c) != 0) {
            CALL_THIS(0x412830, node30);
        }
        node1c = edi + 0x1c;
        FIELD(uint32_t, node1c, 0) = 0x5da678;
        CALL_THIS(0x4123c0, node1c);
        FIELD(uint32_t, node1c, 0) = 0x5da448;
        node4 = edi + 4;
        FIELD(uint32_t, node4, 0) = 0x5da670;
        CALL_THIS(0x54db00, node4);
        FIELD(uint32_t, node4, 0) = 0x5da448;
        CALL_CDECL(0x54a2d0, edi);
    }
}
