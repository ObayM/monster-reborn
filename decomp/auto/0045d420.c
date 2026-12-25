#include "../decomp.h"

/* node of an object list: two ring links, the shared nil node it hangs on, a spare word, and a use count */
typedef struct ObjectListNode {
    struct ObjectListNode *next;   /* 0x00  itself for a fresh node, NULL in the nil node */
    struct ObjectListNode *nil;    /* 0x04  the shared nil node */
    struct ObjectListNode *prev;   /* 0x08  itself for a fresh node, NULL in the nil node */
    uint32_t spare;                /* 0x0c */
    uint32_t uses;                 /* 0x10 */
} ObjectListNode;

/* the list object itself: two id bytes, the first node, a flag byte and a count */
typedef struct ObjectList {
    uint8_t id_lo;             /* 0x00, from the low byte */
    uint8_t id_hi;             /* 0x01 */
    ObjectListNode *head;      /* 0x04 */
    uint8_t flag;              /* 0x08 */
    uint32_t count;            /* 0x0c */
} ObjectList;

/* constructor: stores two id bytes, then hangs a fresh node on the shared nil node, creating that on first use */
GAME_FN(0x45d420, THISCALL, uint8_t *, ObjectList_ConstructSetBody, (ObjectList *self, uint8_t *high_byte, uint8_t *low_byte)) {
    uint32_t guard = 0;
    self->id_lo = *low_byte;
    self->id_hi = *high_byte;
    self->flag = 0;
    CALL(CritSec_Enter, &guard);
    if (DwordMap_Nil == 0) {
        ObjectListNode *nil = (ObjectListNode *)CALL(Mem_Alloc, sizeof(ObjectListNode));
        nil->nil = NULL;
        nil->uses = 1;
        DwordMap_Nil = (uint32_t)nil;
        nil->next = NULL;
        nil = (ObjectListNode *)DwordMap_Nil;
        nil->prev = NULL;
    }
    ObjectListNode *nil = (ObjectListNode *)DwordMap_Nil;
    ObjectList_NilUsers++;
    ObjectListNode *node = (ObjectListNode *)CALL(Mem_Alloc, sizeof(ObjectListNode));
    node->nil = nil;
    node->uses = 0;
    self->head = node;
    self->count = 0;
    node->next = node;
    self->head->prev = self->head;
    CALL_THIS(AT_CritSec_Leave, &guard);
    return (uint8_t *)self;
}
