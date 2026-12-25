#include "../types/std.h"

/* the Window object: a message handler with two strings, a style word, a ring of
 * message handlers with its lock, and a few more bytes the rest of the game uses */
GAME_FN(0x5665d0, THISCALL, uint32_t *, Window_Construct, (uint32_t *self)) {
    uint8_t empty_alloc = 0;    /* the original copies an uninitialized stack byte (an empty std::allocator) */
    uint8_t *base = (uint8_t *)self;
    String *title = (String *)(base + 0x10);
    String *text = (String *)(base + 0x20);
    uint8_t *handlers = base + 0x3c;
    uint32_t *node;

    FIELD(uint32_t, base, 0x00) = ADDR(MessageHandler_Vtable);
    title->alloc = empty_alloc;
    String_Reset(title);
    text->alloc = empty_alloc;
    String_Reset(text);
    FIELD(uint32_t, base, 0x38) = 0x10ca0000;
    handlers[0] = empty_alloc;
    node = (uint32_t *)CALL(Mem_Alloc, 0xc);
    node[0] = (uint32_t)node;
    node[1] = (uint32_t)node;
    FIELD(uint32_t, handlers, 4) = (uint32_t)node;
    FIELD(uint32_t, handlers, 8) = 0;
    CALL(Lockable_Construct, base + 0x48);
    FIELD(uint32_t, base, 0x00) = ADDR(Window_Vtable);
    FIELD(uint32_t, base, 0x04) = 0;
    FIELD(uint32_t, base, 0x08) = 0;
    FIELD(uint8_t, base, 0x64) = 1;
    FIELD(uint8_t, base, 0x65) = 0;
    FIELD(uint8_t, base, 0x66) = 0;
    FIELD(uint8_t, base, 0x67) = 0;
    FIELD(uint32_t, base, 0x68) = 0;
    FIELD(uint8_t, base, 0x6c) = 0;
    return self;
}
