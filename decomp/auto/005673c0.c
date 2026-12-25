#include "../types/win_app.h"

/* one entry of the ring of message handlers */
typedef struct HandlerNode HandlerNode;
struct HandlerNode {
    HandlerNode *next;          /* 0x00 */
    uint8_t unknown_04[4];      /* 0x04 */
    void *handler;              /* 0x08  the object whose window proc is called */
};

/* a ring of handlers behind a sentinel, guarded by a critical section */
typedef struct WindowHandlers {
    uint8_t unknown_00[4];      /* 0x00 */
    HandlerNode *sentinel;      /* 0x04 */
    uint8_t unknown_08[4];      /* 0x08 */
    Lockable lockable;          /* 0x0c */
} WindowHandlers;
_Static_assert(offsetof(WindowHandlers, sentinel) == 0x04 && offsetof(WindowHandlers, lockable) == 0x0c,
    "WindowHandlers");

/* passes the message to every handler until one deals with it, otherwise the previous or default window proc */
GAME_FN(0x5673c0, THISCALL, uint32_t, WindowHandlers_Dispatch, (WindowHandlers *self, uint32_t hwnd, uint32_t msg,
    uint32_t wparam, uint32_t lparam, uint32_t prevProc)) {
    Lockable *lockable = &self->lockable;
    HandlerNode *node;
    uint32_t ret;

    CALL(Lockable_Enter, lockable);

    node = self->sentinel->next;
    if (node != self->sentinel) {
        do {
            void *handler = node->handler;
            uint32_t fn = FIELD(uint32_t, FIELD(uint32_t *, handler, 0), 0);
            ret = CALL_THIS(fn, handler, hwnd, msg, wparam, lparam);
            if (ret != 0) {
                CALL(Lockable_Leave, lockable);
                return ret;
            }
            node = node->next;
        } while (node != self->sentinel);
    }

    CALL(Lockable_Leave, lockable);
    if (prevProc != 0)
        return WIN32(CallWindowProcA, prevProc, hwnd, msg, wparam, lparam);
    return WIN32(DefWindowProcA, hwnd, msg, wparam, lparam);
}
