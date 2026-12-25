#include "../decomp.h"

/* Consumes `amount` from the entry whose node key matches `key` in one of the
   four 16-byte list slots at self+0xb0; returns the remaining count, or 0 when
   the entry was removed (or not found). */
typedef struct EntNode EntNode;
typedef struct EntElem EntElem;
typedef struct EntList EntList;

struct EntNode {
    uint32_t key;   /* 0x00 */
    int32_t count;  /* 0x04 */
};
_Static_assert(offsetof(EntNode, key) == 0 && offsetof(EntNode, count) == 4, "EntNode");

struct EntElem {
    uint32_t *vtbl; /* 0x00 */
    EntNode *node;  /* 0x04 */
    uint32_t pad08; /* 0x08 */
    uint32_t pad0c; /* 0x0c */
};
_Static_assert(offsetof(EntElem, vtbl) == 0 && offsetof(EntElem, node) == 4 && sizeof(EntElem) == 0x10, "EntElem");

struct EntList {
    uint32_t field00; /* 0x00 */
    EntElem *begin;   /* 0x04 */
    EntElem *end;     /* 0x08 */
    uint32_t field0c; /* 0x0c */
};
_Static_assert(offsetof(EntList, begin) == 4 && offsetof(EntList, end) == 8 && sizeof(EntList) == 0x10, "EntList");

static int32_t EntList_Count(EntList *l) {
    uint32_t diff;
    if (!l->begin) return 0;
    diff = (uint32_t)l->end - (uint32_t)l->begin;
    if ((int32_t)diff < 0) return (int32_t)~((~diff) >> 4); /* sar 4 */
    return (int32_t)(diff >> 4);
}

GAME_FN(0x465150, THISCALL, uint32_t, DeckTable_TakeFromList, (uint8_t *self, int32_t slot, uint32_t key, int32_t amount)) {
    EntList *list = (EntList *)(self + (uint32_t)(slot + 0xb) * 0x10u);
    int32_t idx = 0;
    uint32_t off = 0;
    int32_t cnt;

    for (;;) {
        EntElem *e;
        cnt = EntList_Count(list);
        if (idx >= cnt) break;
        e = (EntElem *)((uint8_t *)list->begin + off);
        if (e->node->key == key) break;
        idx++;
        off += 0x10u;
    }
    cnt = EntList_Count(list);
    if (idx == cnt) return 0;

    if (slot == 3) {
        EntElem *e = (EntElem *)((uint8_t *)list->begin + (uint32_t)idx * 0x10u);
        EntNode *node = e->node;
        int32_t c = node->count;
        if (c >= amount) {
            node->count = c - amount;
        }
        e = (EntElem *)((uint8_t *)list->begin + (uint32_t)idx * 0x10u);
        return (uint32_t)e->node->count;
    }

    {
        EntElem *elem = (EntElem *)((uint8_t *)list->begin + (uint32_t)idx * 0x10u);
        EntNode *node = elem->node;
        int32_t c = node->count;
        if (c > amount) {
            node->count = c - amount;
            elem = (EntElem *)((uint8_t *)list->begin + (uint32_t)idx * 0x10u);
            return (uint32_t)elem->node->count;
        }
        {
            EntElem *src = elem + 1;
            EntElem *end = list->end;
            if (src != end) {
                EntElem *dst = src - 1;
                do {
                    CALL(SharedRef_Assign, (uint32_t)dst, (uint32_t)src);
                    src++;
                    dst++;
                } while (src != end);
            }
            end = list->end;
            {
                EntElem *d = end - 1;
                if (d != end) {
                    do {
                        CALL_THIS(d->vtbl[0], (uint32_t)d, 0);
                        d++;
                    } while (d != end);
                }
            }
            list->end = list->end - 1;
            return 0;
        }
    }
}
