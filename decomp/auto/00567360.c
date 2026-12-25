#include "../pixels.h"
#include "../types/win_app.h"

/* one entry of the handler list: next, prev, the object it belongs to */
typedef struct HandlerNode {
    struct HandlerNode *next;   /* 0x00 */
    struct HandlerNode *prev;   /* 0x04 */
    uint32_t handler;           /* 0x08  the object the node was registered for */
} HandlerNode;

/* the object that owns the list, so far as this function uses it */
typedef struct HandlerList {
    uint32_t unknown0;          /* 0x00 */
    HandlerNode *sentinel;      /* 0x04 */
    int32_t count;              /* 0x08 */
    Lockable lock;              /* 0x0c */
} HandlerList;

/* removes every node of the handler list whose object is the given one */
GAME_FN(0x567360, THISCALL, uint32_t, WindowHandlers_Remove, (uint8_t *self, uint32_t handler)) {
    HandlerList *list = (HandlerList *)self;
    CALL(Lockable_Enter, &list->lock);
    for (HandlerNode *node = list->sentinel->next; node != list->sentinel; ) {
        if (node->handler == handler) {
            HandlerNode *next = node->next;
            node->prev->next = next;
            next->prev = node->prev;
            CALL(Mem_Free, node);
            list->count--;
            node = next;
        } else {
            node = node->next;
        }
    }
    return CALL(Lockable_Leave, &list->lock);
}
