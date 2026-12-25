#include "../decomp.h"

/* dispatches a tagged 16-bit command through the object table; tag 0x16 runs the special list-cleanup path */
typedef struct CmdRefNode CmdRefNode;
struct CmdRefNode {
    uint32_t *vtbl;       /* 0x00 */
    uint32_t obj;         /* 0x04 */
    CmdRefNode *next;     /* 0x08 */
    CmdRefNode *prev;     /* 0x0c */
};
_Static_assert(offsetof(CmdRefNode, vtbl) == 0, "CmdRefNode.vtbl");
_Static_assert(offsetof(CmdRefNode, obj) == 4, "CmdRefNode.obj");
_Static_assert(offsetof(CmdRefNode, next) == 8, "CmdRefNode.next");
_Static_assert(offsetof(CmdRefNode, prev) == 0xc, "CmdRefNode.prev");

GAME_FN(0x41d3f0, THISCALL, uint32_t, CardViews_Remove, (uint8_t *self, uint16_t *arg))
{
    uint32_t v = *(volatile uint16_t *)arg;
    uint32_t cls = v & 0x3e;
    CmdRefNode *nodes = (CmdRefNode *)self;

    if (cls == 0x16) {
        CmdRefNode *bank = nodes + (v & 1) * 0x46;
        CmdRefNode *arr = *(CmdRefNode **)((uint8_t *)bank + 4);
        CmdRefNode *end = *(CmdRefNode **)((uint8_t *)bank + 8);
        CmdRefNode *e = arr + ((v >> 6) & 0xff);

        if (e + 1 != end) {
            CmdRefNode *p = e;
            for (;;) {
                CmdRefNode *q = p + 1;
                CALL_THIS(p->vtbl[1], p);
                if (q->next != NULL) {
                    p->next = q;
                    p->prev = q->prev;
                    q->prev->next = p;
                    q->prev = p;
                }
                p->obj = q->obj;
                p += 1;
                if (p + 1 == end)
                    break;
            }
        }

        end = *(CmdRefNode **)((uint8_t *)bank + 8);
        {
            CmdRefNode *q = end - 1;
            if (q != end) {
                do {
                    CALL_THIS(q->vtbl[0], q, 0);
                    q += 1;
                } while (q != end);
            }
        }
        {
            CmdRefNode *new_end = *(CmdRefNode **)((uint8_t *)bank + 8);
            *(CmdRefNode **)((uint8_t *)bank + 8) = new_end - 1;
        }

        v = *(volatile uint16_t *)arg;
        CALL(Hand_RemoveCardPos, v & 1, (v >> 6) & 0xff);
        return CALL(CardViews_RenumberHands, self);
    }

    if (cls < 0xa && (v & 0x3fc0) >= 0x400) {
        uint32_t idx = ((v >> 1) & 0x1f) + 0x11 + (v & 1) * 0x46;
        CmdRefNode *node = nodes + idx;
        return CALL_THIS(node->vtbl[1], node);
    }

    {
        uint32_t idxbase;
        if (cls < 0x14)
            idxbase = ((v >> 6) & 0xff) + ((v >> 1) & 0x1f);
        else
            idxbase = (v >> 1) & 0x1f;
        CmdRefNode *node = nodes + idxbase + (v & 1) * 0x46 + 1;
        return CALL_THIS(node->vtbl[1], node);
    }
}
