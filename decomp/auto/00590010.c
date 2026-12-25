#include "../decomp.h"

/* validates a record against a table and may trigger a notification; its 16-bit return value is always zero */
typedef struct TableRecord {
    uint16_t value;   /* 0x00 */
    uint16_t selector;/* 0x02 */
    uint8_t flags;    /* 0x04 */
} TableRecord;
_Static_assert(offsetof(TableRecord, value) == 0 &&
               offsetof(TableRecord, selector) == 2 &&
               offsetof(TableRecord, flags) == 4, "TableRecord");

GAME_FN(0x590010, CDECLCALL, uint16_t, Run_CardOfSafeReturn, (TableRecord *record)) {
    if ((record->flags & 4) == 0) {
        uint16_t selector = record->selector;
        uint32_t lsb = selector & 1;
        uint32_t row = (selector >> 1) & 0x1f;
        uint32_t offset = row * 0x90u + lsb * 0xd44u;
        uint32_t entry = GAME_VAR(uint32_t, ADDR(Place_Card) + offset) & 0xfffu;

        if ((uint16_t)entry == record->value &&
            (selector & 0x3000u) == 0x1000u) {
            CALL(Player_Draw, lsb, 1);
        }
    }
    return 0;
}
