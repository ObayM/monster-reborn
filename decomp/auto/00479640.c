#include "../decomp.h"

/* links a newly constructed node into a circular list, or leaves it unlinked when the list is empty */
typedef struct List_Node List_Node;
struct List_Node {
    uint32_t vtbl;      /* 0x00 */
    List_Node *prev;    /* 0x04 */
    List_Node *owner;   /* 0x08 */
    List_Node *next;    /* 0x0c */
};
_Static_assert(offsetof(List_Node, vtbl) == 0x00 && offsetof(List_Node, prev) == 0x04 &&
               offsetof(List_Node, owner) == 0x08 && offsetof(List_Node, next) == 0x0c, "List_Node");

GAME_FN(0x479640, CDECLCALL, void, SharedRef_CopyPanel, (List_Node *node, List_Node *list)) {
    if (node == NULL)
        return;

    node->vtbl = ADDR(PanelRef_Vtable);
    if (list->owner != NULL) {
        node->owner = list;
        node->next = list->next;
        list->next->owner = node;
        list->next = node;
        node->prev = list->prev;
    } else {
        node->owner = NULL;
        node->next = NULL;
        node->prev = list->prev;
    }
}
