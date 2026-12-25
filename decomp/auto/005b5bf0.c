#include "../decomp.h"

typedef struct SlotInfo SlotInfo;
struct SlotInfo {
    uint16_t id;      /* 0x00 */
    uint8_t flags;    /* 0x02 */
};
_Static_assert(offsetof(SlotInfo, id) == 0 && offsetof(SlotInfo, flags) == 2, "SlotInfo");

/* checks whether this occupied slot differs from the currently selected active card */
GAME_FN(0x5b5bf0, CDECLCALL, int32_t, Slot_IsDifferentActiveCard, (SlotInfo *slot)) {
    if ((int32_t)CALL(CountActiveSlots_569d50, (uint32_t)(slot->flags & 1)) < 2) {
        return 0;
    }

    uint32_t side = (uint32_t)(slot->flags & 1);
    int32_t status = (int32_t)CALL(sub_5af5a0, side, (uint32_t)slot->id, 0);
    if (status < 0) {
        return 0;
    }

    uint32_t *entry = (uint32_t *)(uintptr_t)CALL(Table_GetEntry);
    uint32_t selected = *entry & 0xfff;
    if (CALL(Card_CheckPredicate, selected) == 0) {
        return 0;
    }
    if (selected == (uint32_t)slot->id) {
        return 0;
    }
    return 1;
}
