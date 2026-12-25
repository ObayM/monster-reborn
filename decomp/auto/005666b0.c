#include "../pixels.h"
#include "../types/win_app.h"

typedef struct ListNode ListNode;
struct ListNode {
    ListNode *next;
    ListNode *prev;
    uint32_t handler;
};

/* message handlers in a list, with the list's lock */
typedef struct HandlerList {
    uint8_t alloc;
    ListNode *head;
    uint32_t count;
    Lockable lock;
} HandlerList;

typedef struct Window {
    uint32_t vtbl;              /* 0x00 */
    uint32_t unknown_04;
    uint32_t hwnd;              /* 0x08 */
    uint8_t fullscreen;
    String title;               /* 0x10 */
    String class_name;          /* 0x20 */
    int32_t width;              /* 0x30 */
    int32_t height;
    uint32_t style;             /* 0x38 */
    HandlerList handlers;       /* 0x3c */
} Window;

/* tears the window down: unregisters it, closes the handle, empties the handler list and releases the two strings */
GAME_FN(0x5666b0, THISCALL, void, Window_Destroy, (uint32_t *self)) {
    Window *window = (Window *)self;
    uint8_t *base = (uint8_t *)self;
    uint32_t *list = (uint32_t *)(base + 0x3c);
    uint32_t out_next;
    uint32_t *head, *node, *next;
    uint8_t *users;
    uint8_t share;

    window->vtbl = ADDR(Window_Vtable);
    CALL(WindowHandlers_Remove, list, base);
    if (window->hwnd != 0) {
        WIN32(DestroyWindow, window->hwnd);
        window->hwnd = 0;
    }
    out_next = (uint32_t)list;
    CALL(Lockable_Destruct, (uint8_t *)list + 0xc);
    head = (uint32_t *)list[1];
    node = (uint32_t *)*head;
    while (node != head) {
        next = (uint32_t *)*node;
        CALL(WindowHandlers_RemoveNode, list, &out_next, node);
        node = next;
    }
    CALL(Mem_Free, list[1]);
    list[1] = 0;
    list[2] = 0;

    if (window->class_name.text != 0) {
        users = (uint8_t *)window->class_name.text - 1;
        share = *users;
        if (share == 0 || share == 0xff) {
            CALL(Mem_Free, users);
        } else {
            *users = (uint8_t)(share - 1);
        }
    }
    String_Reset(&window->class_name);
    if (window->title.text != 0) {
        users = (uint8_t *)window->title.text - 1;
        share = *users;
        if (share == 0 || share == 0xff) {
            CALL(Mem_Free, users);
        } else {
            *users = (uint8_t)(share - 1);
        }
    }
    String_Reset(&window->title);
}
