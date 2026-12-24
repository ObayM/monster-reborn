#include "../decomp.h"

typedef struct CardRef {
    uint16_t id;    /* 0x00 */
    uint8_t flags;  /* 0x02 */
} CardRef;
_Static_assert(offsetof(CardRef, id) == 0 && offsetof(CardRef, flags) == 2, "CardRef");

/* checks whether the selected card passes the threshold and produces a positive selection result */
GAME_FN(0x57f7b0, CDECLCALL, uint32_t, Card_IsSelectable_57f7b0, (CardRef *card)) {
    uint32_t index = card->flags & 1;

    if (FIELD(uint16_t, (uint8_t *)0x00a55d64, index * 0xd44) < 1000) {
        return 0;
    }

    uint32_t cardResult = CALL_CDECL(0x4022e0, (uint32_t)card->id);
    uint32_t result = CALL_CDECL(0x599e30, index, cardResult, 0);
    return ((int32_t)result > 0) ? 1u : 0u;
}
