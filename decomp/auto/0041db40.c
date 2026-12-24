#include "../decomp.h"

typedef struct SharedRef SharedRef;
struct SharedRef {
    uint32_t *vptr;    /* 0x00 */
    uint32_t obj;      /* 0x04 */
    SharedRef *next;   /* 0x08 */
    SharedRef *prev;   /* 0x0c */
};
_Static_assert(offsetof(SharedRef, vptr) == 0 && offsetof(SharedRef, obj) == 4 &&
               offsetof(SharedRef, next) == 8 && offsetof(SharedRef, prev) == 0xc, "SharedRef");

static void SharedRef_AssignLocal_41db40(SharedRef *dst, SharedRef *src) {
    if (dst == src)
        return;
    CALL_THIS(dst->vptr[1], dst);
    if (src->next != NULL) {
        dst->next = src;
        dst->prev = src->prev;
        src->prev->next = dst;
        src->prev = dst;
    }
    dst->obj = src->obj;
}

/* Processes two encoded slot ids, moving shared references between dynamic and fixed tables. */
GAME_FN(0x41db40, THISCALL, uint32_t, sub_41db40_41db40, (uint8_t *self, uint16_t *p1, uint16_t *p2)) {
    uint32_t byval[4];
    uint8_t *base = (uint8_t *)guest_frame();
    uint16_t *ids = (uint16_t *)(base + 0x14);
    SharedRef *nodes = (SharedRef *)(base + 0x1c);
    SharedRef *argref = (SharedRef *)((uint8_t *)byval);
    uint16_t *pid;
    SharedRef *node;
    uint16_t id;
    uint32_t idxValue;
    uint32_t i;

    ids[0] = *p1;
    ids[1] = *p2;
    CALL_STD(0x5c3e67, nodes, 0x10, 2, 0x41def0, 0x40c330);

    for (i = 0; i < 2; ++i) {
        pid = &ids[i];
        node = &nodes[i];
        id = *pid;

        if ((id & 0x3e) == 0x16) {
            uint32_t sel = id & 1;
            uint32_t idx = (id >> 6) & 0xff;
            uint8_t *block = self + sel * 0x460;
            uint8_t *begin = (uint8_t *)FIELD(uint32_t, block, 4);
            SharedRef *target = (SharedRef *)(begin + idx * 0x10);

            SharedRef_AssignLocal_41db40(node, target);

            id = *pid;
            sel = id & 1;
            idx = (id >> 6) & 0xff;
            block = self + sel * 0x460;
            begin = (uint8_t *)FIELD(uint32_t, block, 4);
            {
                uint8_t *end = (uint8_t *)FIELD(uint32_t, block, 8);
                uint8_t *cur = begin + idx * 0x10;
                uint8_t *nxt = cur + 0x10;
                while (nxt != end) {
                    CALL_THIS(0x4433f0, (SharedRef *)cur, (SharedRef *)nxt);
                    cur += 0x10;
                    nxt += 0x10;
                }
            }
            {
                uint8_t *end = (uint8_t *)FIELD(uint32_t, block, 8);
                if (end - 0x10 != end) {
                    SharedRef *last = (SharedRef *)(end - 0x10);
                    CALL_THIS(last->vptr[0], last, 0);
                }
            }
            FIELD(uint32_t, block, 8) = FIELD(uint32_t, block, 8) - 0x10;

            id = *pid;
            CALL_CDECL(0x45c840, (uint32_t)(id & 1), (uint32_t)((id >> 6) & 0xff));
            CALL_THIS(0x41e360, self);
        } else {
            SharedRef *target;
            uint32_t sel;

            if ((id & 0x3e) < 0x14)
                idxValue = ((id >> 6) & 0xff) + ((id >> 1) & 0x1f);
            else
                idxValue = (id >> 1) & 0x1f;
            sel = id & 1;
            target = (SharedRef *)(self + (idxValue + 1 + sel * 0x46) * 0x10);
            SharedRef_AssignLocal_41db40(node, target);

            id = *pid;
            if ((id & 0x3e) < 0x14)
                idxValue = ((id >> 6) & 0xff) + ((id >> 1) & 0x1f);
            else
                idxValue = (id >> 1) & 0x1f;
            sel = id & 1;
            target = (SharedRef *)(self + (idxValue + 1 + sel * 0x46) * 0x10);
            CALL_THIS(target->vptr[1], target);
        }
    }

    for (i = 0; i < 2; ++i) {
        pid = &ids[1 - (int)i];
        node = &nodes[i];
        id = *pid;

        if ((id & 0x3e) == 0x16) {
            uint32_t sel;
            uint8_t *block;

            argref->vptr = (uint32_t *)0x5da440;
            if (node->next != NULL) {
                argref->next = node;
                argref->prev = node->prev;
                node->prev->next = argref;
                node->prev = argref;
            } else {
                argref->next = NULL;
                argref->prev = NULL;
            }
            argref->obj = node->obj;

            sel = id & 1;
            block = self + sel * 0x460;
            CALL_THIS(0x41e990, block, argref->vptr, argref->obj,
                      argref->next, argref->prev);

            id = *pid;
            CALL_CDECL(0x45c640, (uint32_t)(id & 1));
            CALL_THIS(0x41e360, self);
        } else {
            SharedRef *target;
            uint32_t sel;

            if ((id & 0x3e) < 0x14)
                idxValue = ((id >> 6) & 0xff) + ((id >> 1) & 0x1f);
            else
                idxValue = (id >> 1) & 0x1f;
            sel = id & 1;
            target = (SharedRef *)(self + (idxValue + 1 + sel * 0x46) * 0x10);
            SharedRef_AssignLocal_41db40(target, node);
        }

        CALL_THIS(0x4189d0, node->obj, pid);
    }

    return CALL_STD(0x5c3c2d, nodes, 0x10, 2, 0x40c330);
}
