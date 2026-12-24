#include "../decomp.h"

/* processes a card-slot action according to a global mode byte and returns a 16-bit status code */
typedef struct {
    uint16_t id;     /* 0x00 */
    uint16_t field2; /* 0x02 low bit selects slot 0/1 */
    uint8_t flags;   /* 0x04 */
} CardAction;

_Static_assert(offsetof(CardAction, id) == 0 &&
               offsetof(CardAction, field2) == 2 &&
               offsetof(CardAction, flags) == 4, "CardAction");

GAME_FN(0x585420, CDECLCALL, uint16_t, CardAction_Process_585420, (CardAction *p))
{
    uint32_t sel;
    uint32_t mode;

    if ((p->flags & 4) != 0)
        return 0;

    mode = GAME_VAR(uint8_t, 0xa55c8a);
    sel = p->field2 & 1;

    if (mode == 0x7e) {
        uint32_t entry = CALL_CDECL(0x40cab0, 1, 0, 0, 0xc, sel);
        CALL_CDECL(0x5ada20, sel, entry, 1, 0, 0, 0xc, sel);
        return 0;
    }
    if (mode == 0x7f) {
        uint32_t id = CALL_CDECL(0x4022e0, (uint32_t)p->id, 0);
        id &= 0xffff;
        CALL_CDECL(0x40c940, sel, 6, id, 0);
        return 0x7e;
    }
    if (mode == 0x80) {
        if (GAME_VAR(uint8_t, 0xa55d6b + sel * 0xd44) == 0)
            return 0;
        if (CALL_CDECL(0x56a000, sel) == 0)
            return 0;
        if (CALL_CDECL(0x570b40, sel) == 0)
            return 0;
        if ((((GAME_VAR(uint8_t, 0xa54e5c) >> 1) & 3) >> sel) & 1) {
            CALL_CDECL(0x5af5a0, sel, (uint32_t)p->id, 0);
            return 0x7e;
        }
        CALL_CDECL(0x5bf800, 0x1a);
        return 0x7f;
    }
    return 0;
}
