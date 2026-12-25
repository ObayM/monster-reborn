#include "../decomp.h"

/* find entry in vector group `idx` whose key (+4) matches param's key; record index and group in this */
GAME_FN(0x467130, THISCALL, void, DeckTable_SetSelection, (uint8_t *self, int32_t idx, uint8_t *key)) {
    int32_t i = 0;
    int32_t off = 0;
    for (;;) {
        uint8_t *grp = self + (idx + 2) * 0x10;
        int32_t begin = FIELD(int32_t, grp, 4);
        int32_t cnt;
        if (begin == 0) {
            cnt = 0;
        } else {
            cnt = (FIELD(int32_t, grp, 8) - begin) >> 4;
        }
        if (i >= cnt) break;
        {
            int32_t kv = FIELD(int32_t, key, 4);
            uint8_t *arr = (uint8_t *)FIELD(uint32_t, self, idx * 0x10 + 0x24);
            if (kv == FIELD(int32_t, arr, off + 4)) {
                FIELD(int32_t, self, 0x1a0) = i;
                FIELD(int32_t, self, 0x1a8) = idx;
                if (idx == 3) {
                    uint8_t *base = (uint8_t *)FIELD(uint32_t, self, 0x54);
                    uint8_t *e = (uint8_t *)FIELD(uint32_t, base, (i << 4) + 4);
                    FIELD(int32_t, self, 0x1a4) = FIELD(int32_t, e, 0x50);
                }
                FIELD(int32_t, self, 0x1a8) = idx;
                return;
            }
        }
        i++;
        off += 0x10;
    }
}
