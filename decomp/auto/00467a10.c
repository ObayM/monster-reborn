#include "../decomp.h"

/* counts entries in a 16-byte-stride range (at this+0x24+idx*0x10) whose object has a nonzero field 0x44 or equals the global at DeckTable_PointedTile */
GAME_FN(0x467a10, THISCALL, int32_t, DeckTable_CountPickedInRow, (uint8_t *self, int32_t idx)) {
    uint8_t *p = self + idx * 0x10;
    int32_t count = 0;
    uint8_t *cur = FIELD(uint8_t *, p, 0x24);
    uint8_t *end = FIELD(uint8_t *, p, 0x28);
    while (cur != end) {
        uint8_t *obj = FIELD(uint8_t *, cur, 4);
        if (FIELD(int32_t, obj, 0x44) != 0 || GAME_VAR(uint8_t *, ADDR(DeckTable_PointedTile)) == obj) {
            count++;
        }
        cur += 0x10;
    }
    return count;
}
