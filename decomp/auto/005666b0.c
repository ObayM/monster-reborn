#include "../decomp.h"

/* destructor-like teardown: destroys the window, clears the list at +0x3c, releases two refcounted strings */
GAME_FN(0x5666b0, THISCALL, void, sub_5666b0, (uint32_t *self)) {
    uint8_t *base = (uint8_t *)self;
    uint32_t *list = (uint32_t *)(base + 0x3c);
    uint32_t local_10;
    uint32_t *head, *node, *next;
    uint8_t *p;
    uint8_t c;

    FIELD(uint32_t, base, 0) = 0x5dcdfc;
    CALL_THIS(0x567360, list, base);
    if (FIELD(uint32_t, base, 8) != 0) {
        CALL_STD(GAME_VAR(uint32_t, 0x5da2ec), FIELD(uint32_t, base, 8));
        FIELD(uint32_t, base, 8) = 0;
    }
    local_10 = (uint32_t)list;
    CALL_THIS(0x496650, (uint8_t *)list + 0xc);
    head = (uint32_t *)list[1];
    node = (uint32_t *)*head;
    while (node != head) {
        next = (uint32_t *)*node;
        CALL_THIS(0x567290, list, &local_10, node);
        node = next;
    }
    CALL_CDECL(0x54a2d0, list[1]);
    list[1] = 0;
    list[2] = 0;

    if (FIELD(uint32_t, base, 0x24) != 0) {
        p = (uint8_t *)FIELD(uint32_t, base, 0x24) - 1;
        c = *p;
        if (c == 0 || c == 0xff) {
            CALL_CDECL(0x54a2d0, p);
        } else {
            *p = (uint8_t)(c - 1);
        }
    }
    FIELD(uint32_t, base, 0x24) = 0;
    FIELD(uint32_t, base, 0x28) = 0;
    FIELD(uint32_t, base, 0x2c) = 0;

    if (FIELD(uint32_t, base, 0x14) != 0) {
        p = (uint8_t *)FIELD(uint32_t, base, 0x14) - 1;
        c = *p;
        if (c == 0 || c == 0xff) {
            CALL_CDECL(0x54a2d0, p);
        } else {
            *p = (uint8_t)(c - 1);
        }
    }
    FIELD(uint32_t, base, 0x14) = 0;
    FIELD(uint32_t, base, 0x18) = 0;
    FIELD(uint32_t, base, 0x1c) = 0;
}
