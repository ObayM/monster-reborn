#include "../decomp.h"

typedef struct EventSlot EventSlot;
struct EventSlot {
    uint16_t word0;  /* 0x00 */
    uint16_t word1;  /* 0x02 */
    uint8_t flags;   /* 0x04 */
};
_Static_assert(offsetof(EventSlot, word0) == 0 &&
               offsetof(EventSlot, word1) == 2 &&
               offsetof(EventSlot, flags) == 4, "EventSlot");

/* Handles one control slot, posting events or returning a state code according to the current mode. */
GAME_FN(0x585540, CDECLCALL, uint16_t, Event_HandleSlot_585540, (EventSlot *slot)) {
    uint32_t mode;
    uint32_t rand_val;
    uint16_t w1;
    uint16_t w1b;
    uint16_t w0;
    uint16_t global_word;
    uint16_t global_word2;
    uint32_t b;
    uint32_t p1;
    uint32_t p2;
    uint32_t p4;
    uint32_t eq;

    if ((slot->flags & 4u) != 0u) {
        return 0u;
    }

    mode = (uint32_t)GAME_VAR(uint8_t, 0xa55c8a);

    if (mode == 0x7fu) {
        rand_val = CALL_CDECL(0x5bddb0, 2);
        w1 = FIELD(uint16_t, slot, 2);
        global_word = GAME_VAR(uint16_t, 0xa558b4);
        p1 = ((((rand_val & 0xffff0000u) | (uint32_t)w1) << 15) | 0xe0u);
        p4 = ((uint32_t)(uint8_t)w1 >> 1) & 0x1fu;
        CALL_CDECL(0x5b9170, p1, (uint32_t)global_word, rand_val, p4);

        w1b = FIELD(uint16_t, slot, 2);
        global_word2 = GAME_VAR(uint16_t, 0xa558b4);
        w0 = FIELD(uint16_t, slot, 0);
        b = (uint32_t)(uint8_t)w1b;
        eq = (rand_val == (uint32_t)global_word2) ? 1u : 0u;

        CALL_CDECL(0x5747e0,
                   (uint32_t)w1b & 1u,
                   (uint32_t)w0,
                   (((b >> 1) & 0x1fu) << 8) | (b & 1u),
                   (eq << 8) | 0xcu);
        return 10u;
    }

    if (mode == 0x80u) {
        uint32_t bits = (((uint32_t)GAME_VAR(uint8_t, 0xa54e5c)) >> 1) & 3u;
        uint32_t shift = (uint32_t)FIELD(uint8_t, slot, 2) & 1u;

        if (((bits >> shift) & 1u) != 0u) {
            rand_val = CALL_CDECL(0x5bddb0, 2);
            GAME_VAR(uint16_t, 0xa558b4) = (uint16_t)rand_val;
            return 0x7fu;
        }
        CALL_CDECL(0x5bf800, 0x38);
        CALL_CDECL(0x5bf9a0, 7, 0);
        return 0x7fu;
    }

    {
        uint32_t d = mode - 0x80u;
        w1 = FIELD(uint16_t, slot, 2);
        b = (uint32_t)(uint8_t)w1;
        p1 = ((((d & 0xffff0000u) | (uint32_t)w1) << 15) | 0x94u);
        p2 = (b >> 1) & 0x1fu;
        CALL_CDECL(0x5b9170, p1, p2, 0, 0);
        return 0u;
    }
}
