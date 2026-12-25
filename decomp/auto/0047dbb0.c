#include "../decomp.h"

/* builds the sorted list of IDs (1..0x45a) matching a flag mask, counting entries and pages of 50 */
GAME_FN(0x47dbb0, THISCALL, uint32_t, CardAlbum_BuildList, (uint32_t self)) {
    uint32_t mask;
    int32_t i;
    int32_t off = 0;

    if (FIELD(uint8_t, self, 0x43c) == 0) {
        mask = CALL(CardPack_GetMask);
    } else {
        mask = CALL(CardPack_GetMaskUpTo);
    }
    FIELD(int32_t, self, 0x434) = 0;
    for (i = 1; i < 0x45b; i++) {
        uint32_t r = CALL(CardPack_GetEntry, i);
        if (((r & mask) & 0xFFFF) != 0) {
            FIELD(int32_t, self, 0x434) = FIELD(int32_t, self, 0x434) + 1;
        }
    }
    FIELD(int32_t, self, 0x438) = ((int32_t)FIELD(int32_t, self, 0x434) + 0x31) / 0x32;
    CALL(AutoArray_Allocate, self + 0x444, FIELD(int32_t, self, 0x434));
    FIELD(int32_t, self, 0x430) = 0;
    for (i = 1; i < 0x45b; i++) {
        uint32_t r = CALL(CardPack_GetEntry, i);
        if (((r & mask) & 0xFFFF) != 0) {
            uint32_t base = FIELD(uint32_t, self, 0x448);
            off += 4;
            FIELD(int32_t, base, off - 4) = i;
            FIELD(int32_t, self, 0x430) = FIELD(int32_t, self, 0x430) +
                (GAME_VAR(uint8_t, 0xa53cce + 2 * (i - 1)) != 0 ? 1 : 0);
        }
    }
    return CALL(Qsort_Sort, FIELD(uint32_t, self, 0x448), FIELD(uint32_t, self, 0x434), 4, AT_Card_CompareOrder);
}
