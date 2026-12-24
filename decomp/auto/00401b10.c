#include "../decomp.h"

/* Clears all entries of the intrusive list rooted at this+0x26c, freeing their contents. */
GAME_FN(0x401b10, THISCALL, void, List_Clear_401b10, (uint8_t *self)) {
    uint8_t *head = FIELD(uint8_t *, self, 0x26c);
    uint8_t *sentinel = self + 0x254;
    uint8_t *entry;
    uint8_t *next;

    if (head == sentinel) {
        FIELD(uint8_t *, self, 0x26c) = sentinel;
        return;
    }

    entry = head;
    do {
        uint8_t *p;
        uint8_t *vt;

        next = FIELD(uint8_t *, entry, 0x18);

        p = FIELD(uint8_t *, entry, 0x00);
        if (p != (uint8_t *)0) {
            uint32_t inner = FIELD(uint32_t, p, 0x30);
            if (inner != 0) {
                CALL_CDECL(0x54a2d0, inner);
                p = FIELD(uint8_t *, entry, 0x00);
                FIELD(uint32_t, p, 0x30) = 0;
            }
            p = FIELD(uint8_t *, entry, 0x00);
            if (p != (uint8_t *)0) {
                CALL_CDECL(0x54a2d0, p);
                FIELD(uint8_t *, entry, 0x00) = (uint8_t *)0;
            }
        }

        p = FIELD(uint8_t *, entry, 0x04);
        if (p != (uint8_t *)0) {
            vt = *(uint8_t **)p;
            CALL_STD(FIELD(uint32_t, vt, 0x08), p);
            FIELD(uint8_t *, entry, 0x04) = (uint8_t *)0;
        }

        p = FIELD(uint8_t *, entry, 0x08);
        if (p != (uint8_t *)0) {
            vt = *(uint8_t **)p;
            CALL_STD(FIELD(uint32_t, vt, 0x08), p);
            FIELD(uint8_t *, entry, 0x08) = (uint8_t *)0;
        }

        if (entry != (uint8_t *)0) {
            p = FIELD(uint8_t *, entry, 0x00);
            if (p != (uint8_t *)0) {
                uint32_t inner = FIELD(uint32_t, p, 0x30);
                if (inner != 0) {
                    CALL_CDECL(0x54a2d0, inner);
                    p = FIELD(uint8_t *, entry, 0x00);
                    FIELD(uint32_t, p, 0x30) = 0;
                }
                p = FIELD(uint8_t *, entry, 0x00);
                if (p != (uint8_t *)0) {
                    CALL_CDECL(0x54a2d0, p);
                    FIELD(uint8_t *, entry, 0x00) = (uint8_t *)0;
                }
            }

            p = FIELD(uint8_t *, entry, 0x04);
            if (p != (uint8_t *)0) {
                vt = *(uint8_t **)p;
                CALL_STD(FIELD(uint32_t, vt, 0x08), p);
                FIELD(uint8_t *, entry, 0x04) = (uint8_t *)0;
            }

            p = FIELD(uint8_t *, entry, 0x08);
            if (p != (uint8_t *)0) {
                vt = *(uint8_t **)p;
                CALL_STD(FIELD(uint32_t, vt, 0x08), p);
                FIELD(uint8_t *, entry, 0x08) = (uint8_t *)0;
            }

            CALL_CDECL(0x54a2d0, entry);
        }

        entry = next;
    } while (next != sentinel);

    FIELD(uint8_t *, self, 0x26c) = sentinel;
}
