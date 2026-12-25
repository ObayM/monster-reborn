#include "../decomp.h"

/* tears down an object's element array and two list-like sub-objects, resetting vtable pointers to base classes */
GAME_FN(0x4a86c0, THISCALL, void, sub_4a86c0, (uint8_t *self))
{
    uint32_t end, i;

    FIELD(uint32_t, self, 0x00) = 0x5dc6e0;
    end = FIELD(uint32_t, self, 0x44);
    i = FIELD(uint32_t, self, 0x40);
    if (i != end) {
        do {
            uint32_t vtbl = FIELD(uint32_t, (uint8_t *)i, 0x00);
            CALL_THIS(FIELD(uint32_t, (uint8_t *)vtbl, 0x00), i, 0);
            i += 0x10;
        } while (i != end);
    }
    CALL(sub_54a2d0, FIELD(uint32_t, self, 0x40));
    FIELD(uint32_t, self, 0x40) = 0;
    FIELD(uint32_t, self, 0x44) = 0;
    FIELD(uint32_t, self, 0x48) = 0;

    {
        uint8_t *s = self + 0x1c;
        uint32_t p = FIELD(uint32_t, s, 0x10);
        FIELD(uint32_t, s, 0x00) = 0x5dc6e8;
        if (p != 0) {
            if ((uint8_t *)p == s) {
                CALL(sub_54a2d0, FIELD(uint32_t, s, 0x04));
            } else {
                uint32_t prev = FIELD(uint32_t, s, 0x14);
                FIELD(uint32_t, (uint8_t *)p, 0x14) = prev;
                uint32_t prev2 = FIELD(uint32_t, s, 0x14);
                uint32_t next = FIELD(uint32_t, s, 0x10);
                FIELD(uint32_t, (uint8_t *)prev2, 0x10) = next;
            }
            FIELD(uint32_t, s, 0x14) = 0;
            FIELD(uint32_t, s, 0x10) = 0;
        }
        FIELD(uint32_t, s, 0x04) = 0;
        FIELD(uint32_t, s, 0x0c) = 0;
        FIELD(uint32_t, s, 0x00) = STR(0x5daf3c, " >D");
    }

    {
        uint8_t *s = self + 0x04;
        uint32_t p = FIELD(uint32_t, s, 0x10);
        FIELD(uint32_t, s, 0x00) = 0x5dc6e4;
        if (p != 0) {
            if ((uint8_t *)p == s) {
                CALL(sub_54a2d0, FIELD(uint32_t, s, 0x04));
            } else {
                uint32_t prev = FIELD(uint32_t, s, 0x14);
                FIELD(uint32_t, (uint8_t *)p, 0x14) = prev;
                uint32_t prev2 = FIELD(uint32_t, s, 0x14);
                uint32_t next = FIELD(uint32_t, s, 0x10);
                FIELD(uint32_t, (uint8_t *)prev2, 0x10) = next;
            }
            FIELD(uint32_t, s, 0x14) = 0;
            FIELD(uint32_t, s, 0x10) = 0;
        }
        FIELD(uint32_t, s, 0x04) = 0;
        FIELD(uint32_t, s, 0x0c) = 0;
        FIELD(uint32_t, s, 0x00) = STR(0x5daf3c, " >D");
    }
}
