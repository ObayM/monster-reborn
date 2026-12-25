#include "../decomp.h"

/* Looks up an entry by index and passes derived coordinates to PointerGlide_StartIfKeysUsed. */
typedef struct Dat_48df60 {
    uint8_t pad0[0x18];   /* 0x00 */
    uint32_t indexBase;   /* 0x18 */
    uint8_t pad1[0x08];   /* 0x1c */
    uint32_t table;       /* 0x24 */
} Dat_48df60;
_Static_assert(offsetof(Dat_48df60, indexBase) == 0x18 &&
               offsetof(Dat_48df60, table) == 0x24, "Dat_48df60");

GAME_FN(0x48df60, THISCALL, uint32_t, TutorialMenu_MoveCursorToItem, (Dat_48df60 *self, int32_t index)) {
    if (index >= 0) {
        uint32_t idx = self->indexBase + (uint32_t)index;
        uint32_t table = self->table;
        int32_t value = (int32_t)FIELD(uint32_t, (void *)table, idx * 8u + 0xcu);
        uint32_t q = (uint32_t)(value / 1000 + 0x40);
        uint32_t r = (uint32_t)(value % 1000 + 0x20);
        uint32_t ecx = Pointer_Object;
        return CALL(PointerGlide_StartIfKeysUsed, ecx, r, q, r);
    }
    return (uint32_t)index;
}
