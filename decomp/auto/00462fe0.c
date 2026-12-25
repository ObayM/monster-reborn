#include "../decomp.h"

/* removes every element whose object (at +4) reports false from vtable slot 1, shifting later elements down and destroying the last one */
GAME_FN(0x462fe0, THISCALL, void, DeckTable_RemoveArrived, (uint32_t self)) {
    uint32_t cur = FIELD(uint32_t, self, 4);
    if (cur != FIELD(uint32_t, self, 8)) {
        uint32_t nxt = cur + 0x10;
        do {
            uint32_t obj = FIELD(uint32_t, cur, 4);
            uint32_t r = CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, obj, 0), 4), obj);
            if ((r & 0xff) == 0) {
                uint32_t end = FIELD(uint32_t, self, 8);
                if (nxt != end) {
                    uint32_t src = nxt;
                    do {
                        uint32_t dest = src - 0x10;
                        if (dest != src) {
                            CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, dest, 0), 4), dest);
                            if (FIELD(uint32_t, src, 8) != 0) {
                                uint32_t p;
                                FIELD(uint32_t, dest, 8) = src;
                                FIELD(uint32_t, dest, 0xc) = FIELD(uint32_t, src, 0xc);
                                p = FIELD(uint32_t, src, 0xc);
                                FIELD(uint32_t, p, 8) = dest;
                                FIELD(uint32_t, src, 0xc) = dest;
                            }
                            FIELD(uint32_t, dest, 4) = FIELD(uint32_t, src, 4);
                        }
                        src += 0x10;
                    } while (src != end);
                }
                {
                    uint32_t e = FIELD(uint32_t, self, 8);
                    uint32_t p = e - 0x10;
                    while (p != e) {
                        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, p, 0), 0), p, 0);
                        p += 0x10;
                    }
                    FIELD(uint32_t, self, 8) = FIELD(uint32_t, self, 8) - 0x10;
                }
            } else {
                cur += 0x10;
                nxt += 0x10;
            }
        } while (cur != FIELD(uint32_t, self, 8));
    }
}
