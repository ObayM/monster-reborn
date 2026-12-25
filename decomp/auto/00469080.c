#include "../decomp.h"

typedef struct Unk469080 {
    uint8_t  pad00[4];     /* 0x00 */
    uint32_t mode;         /* 0x04 */
    uint8_t  pad08[4];     /* 0x08 */
    uint32_t idx0c;        /* 0x0c */
    uint32_t idx10;        /* 0x10 */
    uint8_t  pad14[8];     /* 0x14 */
    int32_t  idx1c;        /* 0x1c */
    uint8_t  pad20[4];     /* 0x20 */
    uint8_t  slot24[0x30]; /* 0x24 inline 0x10-stride slots, each holding a table pointer */
    uint8_t *tbl54;        /* 0x54 pointer to a 0x10-stride table */
} Unk469080;
_Static_assert(offsetof(Unk469080, mode) == 0x04 && offsetof(Unk469080, idx0c) == 0x0c &&
               offsetof(Unk469080, idx10) == 0x10 && offsetof(Unk469080, idx1c) == 0x1c &&
               offsetof(Unk469080, slot24) == 0x24 && offsetof(Unk469080, tbl54) == 0x54, "Unk469080");

/* looks up an entry value (field at +4 of a 0x10-stride table) selected by a mode and indices */
GAME_FN(0x469080, THISCALL, uint32_t, DeckTable_GetCursorCard,
        (Unk469080 *self, uint32_t *outA, uint32_t *outB)) {
    uint32_t ret = 0;
    int32_t idx = self->idx1c;
    if (idx < 0) {
        return ret;
    }
    uint32_t mode = self->mode;
    if (mode == 1) {
        uint32_t idxu = (uint32_t)idx;
        *outA = idxu;
        uint32_t i2 = self->idx0c;
        *outB = i2;
        const uint8_t *slot = *(const uint8_t **)(self->slot24 + (idxu << 4));
        ret = *(const uint32_t *)(slot + (i2 << 4) + 4);
    } else if (mode == 2) {
        *outA = 3;
        uint32_t i2 = self->idx10;
        *outB = i2;
        const uint8_t *tbl = self->tbl54;
        ret = *(const uint32_t *)(tbl + (i2 << 4) + 4);
    }
    return ret;
}
