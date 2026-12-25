#include "../decomp.h"

typedef struct SlotInfo SlotInfo;
struct SlotInfo {
    uint16_t id;      /* 0x00 */
    uint8_t flags;    /* 0x02 */
};
_Static_assert(offsetof(SlotInfo, id) == 0 && offsetof(SlotInfo, flags) == 2, "SlotInfo");

GAME_FN(0x5b5bf0, CDECLCALL, int32_t, Cpu_WantsCrimsonSentry, (SlotInfo *slot)) {
    if ((int32_t)CALL(Field_CountMonsters, (uint32_t)(slot->flags & 1)) < 2) {
        return 0;
    }

    uint32_t side = (uint32_t)(slot->flags & 1);
    int32_t status = (int32_t)CALL(Cpu_PickCard, side, (uint32_t)slot->id, 0);
    if (status < 0) {
        return 0;
    }

    uint32_t *entry = (uint32_t *)(uintptr_t)CALL(Table_GetEntry);
    uint32_t selected = *entry & 0xfff;
    if (CALL(Card_IsEffectMonster, selected) == 0) {
        return 0;
    }
    if (selected == (uint32_t)slot->id) {
        return 0;
    }
    return 1;
}
