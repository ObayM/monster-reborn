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
    uint8_t alloc;              /* the empty allocator */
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
    uint8_t unknown_64;         /* 0x64 */
    uint8_t unknown_65;
    uint8_t has_menu;           /* 0x66 */
    uint8_t unknown_67;
    uint32_t old_proc;          /* 0x68 */
    uint8_t unknown_6c;
} Window;

/* A message handler with a title, a class name and a list of further handlers. */
GAME_FN(0x5665d0, THISCALL, uint32_t *, Window_Construct, (uint32_t *self)) {
    Window *window = (Window *)self;
    uint8_t empty_alloc = 0;    /* the original copies an uninitialized stack byte (an empty std::allocator) */

    window->vtbl = ADDR(MessageHandler_Vtable);
    window->title.alloc = empty_alloc;
    String_Reset(&window->title);
    window->class_name.alloc = empty_alloc;
    String_Reset(&window->class_name);
    window->style = 0x10ca0000;
    window->handlers.alloc = empty_alloc;

    ListNode *head = (ListNode *)CALL(Mem_Alloc, 0xc);
    head->next = head;
    head->prev = head;
    window->handlers.head = head;
    window->handlers.count = 0;
    CALL(Lockable_Construct, &window->handlers.lock);

    window->vtbl = ADDR(Window_Vtable);
    window->unknown_04 = 0;
    window->hwnd = 0;
    window->unknown_64 = 1;
    window->unknown_65 = 0;
    window->has_menu = 0;
    window->unknown_67 = 0;
    window->old_proc = 0;
    window->unknown_6c = 0;
    return self;
}
