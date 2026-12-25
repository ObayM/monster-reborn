#include "../decomp.h"

/* item action dispatcher keyed by a global mode byte; returns 0, 0x7e or 0x7f */
typedef struct {
    uint16_t w0;    /* 0x00 */
    uint16_t w2;    /* 0x02 */
    uint8_t  flags; /* 0x04 */
} Item_585640;
_Static_assert(offsetof(Item_585640, w0) == 0 && offsetof(Item_585640, w2) == 2 && offsetof(Item_585640, flags) == 4, "Item_585640");

GAME_FN(0x585640, CDECLCALL, uint16_t, Run_GaleDogra, (Item_585640 *item)) {
    uint8_t mode;
    uint32_t bit;
    uint32_t id;

    if (item->flags & 4) return 0;

    mode = GAME_VAR(uint8_t, Ask_RunStep);
    if (mode == 0x7e) {
        uint32_t entry = CALL(Table_GetEntry);
        uint32_t idx = (uint32_t)(*(uint16_t *)entry) & 0xfff;
        id = CALL(Card_Kind, idx) & 0xffff;
        bit = item->w2 & 1;
        CALL(Deck_SendKindToGrave, bit, id, 0, 0);
        return 0;
    }
    if (mode == 0x7f) {
        id = CALL(Card_Kind, (uint32_t)item->w0) & 0xffff;
        bit = item->w2 & 1;
        CALL(Selection_Open, bit, 6, id, 0);
        return 0x7e;
    }
    if (mode == 0x80) {
        uint8_t tbl;
        uint8_t b;
        bit = item->w2 & 1;
        tbl = bit ? GAME_VAR(uint8_t, 0xa56aaf) : GAME_VAR(uint8_t, Player_FusionCount);
        if (tbl == 0) return 0;
        b = GAME_VAR(uint8_t, Duel_Seats);
        if (((((uint32_t)(b >> 1) & 3) >> bit) & 1) != 0) {
            CALL(Cpu_PickCard, bit, (uint32_t)item->w0, 0);
            return 0x7e;
        }
        CALL(Dialog_SetText, 0x1b);
        return 0x7f;
    }
    return 0;
}
