#include "../decomp.h"

/* returns a status bit for an entry selected by fields of param1 */
GAME_FN(0x57ff50, CDECLCALL, uint32_t, sub_57ff50, (uint8_t *param1, uint32_t param2, uint32_t param3)) {
    uint32_t raw = FIELD(uint16_t, param1, 2);
    uint32_t selector = raw & 1u;
    uint32_t index = (raw >> 1) & 0x1fu;
    uint32_t lookup;
    uint32_t tableIndex;
    uint16_t entry;

    if (param3 != 0) {
        return 0;
    }

    lookup = CALL(Table_Lookup_56d560, selector, index);
    if ((uint16_t)lookup != 0xffffu) {
        return 0;
    }

    tableIndex = CALL(Field_FindFreeSpellZone, selector);
    if (tableIndex == 0xffffffffu) {
        return 0;
    }

    entry = *(uint16_t *)((uint8_t *)Place_Flags + selector * 0xd44u + index * 0x90u);
    return ((uint32_t)entry >> 9) & 1u;
}
