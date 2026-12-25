#include "../decomp.h"

typedef struct SharedNode SharedNode;
struct SharedNode {
    uint32_t vtbl;      /* 0x00 */
    uint32_t field04;   /* 0x04 */
    uint32_t field08;   /* 0x08 */
    uint32_t field0c;   /* 0x0c */
    SharedNode *next;   /* 0x10 */
    SharedNode *prev;   /* 0x14 */
};
_Static_assert(offsetof(SharedNode, vtbl) == 0 && offsetof(SharedNode, field04) == 4 &&
               offsetof(SharedNode, field08) == 8 && offsetof(SharedNode, field0c) == 0xc &&
               offsetof(SharedNode, next) == 0x10 && offsetof(SharedNode, prev) == 0x14, "SharedNode");

typedef struct LocalTmp LocalTmp;
struct LocalTmp {
    uint32_t key;       /* 0x00 */
    uint32_t out;       /* 0x04 */
    SharedNode node;    /* 0x08 */
};
_Static_assert(offsetof(LocalTmp, key) == 0 && offsetof(LocalTmp, out) == 4 &&
               offsetof(LocalTmp, node) == 8, "LocalTmp");

/* pops one shared reference under a critical section and copies it to out */
GAME_FN(0x443f80, THISCALL, SharedNode*, NetPeer_PopPacket, (uint8_t *self, SharedNode *out)) {
    LocalTmp tmp;

    tmp.key = 0;
    tmp.out = ORIG_STACK(uint32_t, 0x10);
    tmp.node.vtbl = ADDR(Packet_Vtable);
    tmp.node.field04 = 0;
    tmp.node.field08 = 0;
    tmp.node.field0c = 0;
    tmp.node.next = (SharedNode *)0;
    tmp.node.prev = (SharedNode *)0;

    if (*(uint32_t *)(self + 0x20) != 0) {
        uint32_t *pp;
        uint8_t *item;
        SharedNode *src;
        uint32_t helperRet;
        uint8_t *removed;
        uint32_t p4, p0, p0b, p4b;
        uint32_t *vt;

        CALL(Lockable_Enter, self + 0x24);

        pp = *(uint32_t **)(self + 0x1c);
        item = (uint8_t *)*pp;
        src = (SharedNode *)(item + 8);

        if ((SharedNode *)&tmp.node != src) {
            if (tmp.node.next != (SharedNode *)0) {
                SharedNode *n = tmp.node.next;
                SharedNode *p = tmp.node.prev;
                if (n == &tmp.node) {
                    CALL(Mem_Free, tmp.node.field04);
                } else {
                    n->prev = p;
                    p = tmp.node.prev;
                    n = tmp.node.next;
                    p->next = n;
                }
                tmp.node.prev = (SharedNode *)0;
                tmp.node.next = (SharedNode *)0;
            }

            tmp.node.field04 = 0;
            tmp.node.field0c = 0;

            if (src->next != (SharedNode *)0) {
                tmp.node.next = src;
                tmp.node.prev = src->prev;
                src->prev->next = &tmp.node;
                src->prev = &tmp.node;
            }

            tmp.node.field04 = src->field04;
            tmp.node.field08 = src->field08;
            tmp.node.field0c = src->field0c;
        }

        tmp.key = (uint32_t)item;
        helperRet = CALL(List_PopHead, &tmp.key, &tmp.out, 0);
        removed = (uint8_t *)(*(uint32_t *)helperRet);

        p4 = *(uint32_t *)(removed + 4);
        p0 = *(uint32_t *)(removed + 0);
        *(uint32_t *)p4 = p0;
        p0b = *(uint32_t *)(removed + 0);
        p4b = *(uint32_t *)(removed + 4);
        *(uint32_t *)(p0b + 4) = p4b;

        vt = *(uint32_t **)(removed + 8);
        CALL_THIS(vt[0], removed + 8, 0);
        CALL(Mem_Free, removed);

        *(uint32_t *)(self + 0x20) = *(uint32_t *)(self + 0x20) - 1;
        CALL(Lockable_Leave, self + 0x24);
    }

    {
        uint32_t t_next0 = (uint32_t)tmp.node.next;
        uint32_t t_prev0 = (uint32_t)tmp.node.prev;
        uint32_t ecx_cleanup;
        uint32_t v8, v4, vc;

        out->vtbl = ADDR(Packet_Vtable);

        if (t_next0 != 0) {
            SharedNode *oldprev = (SharedNode *)t_prev0;
            out->prev = oldprev;
            out->next = &tmp.node;
            oldprev->next = out;
            ecx_cleanup = (uint32_t)tmp.node.next;
            tmp.node.prev = out;
        } else {
            out->prev = (SharedNode *)0;
            out->next = (SharedNode *)0;
            ecx_cleanup = t_next0;
        }

        v8 = tmp.node.field08;
        v4 = tmp.node.field04;
        out->field08 = v8;
        vc = tmp.node.field0c;
        out->field04 = v4;
        out->field0c = vc;
        tmp.node.vtbl = ADDR(Packet_Vtable);

        if (ecx_cleanup != 0) {
            if (ecx_cleanup == (uint32_t)&tmp.node) {
                CALL(Mem_Free, v4);
            } else {
                SharedNode *n = (SharedNode *)ecx_cleanup;
                SharedNode *tp;
                SharedNode *tn;
                n->prev = out;
                tp = tmp.node.prev;
                tn = tmp.node.next;
                tp->next = tn;
            }
        }
    }

    return out;
}
