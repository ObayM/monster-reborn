#include "../decomp.h"

/* sets up the weapon/action slot animation state for a unit and updates the global mode */
GAME_FN(0x46cab0, THISCALL, void, TrunkPanel_SortBy, (uint8_t *self, int32_t param_2, uint8_t param_3)) {
    uint8_t *mgr = (uint8_t *)(uintptr_t)(uint32_t)DeckTable_Current;
    uint8_t *obj;
    int32_t edi;
    int32_t idx;

    if (FIELD(uint32_t, mgr, 0x54) == 0)
        return;
    if (((FIELD(uint32_t, mgr, 0x58) - FIELD(uint32_t, mgr, 0x54)) & 0xfffffff0u) == 0)
        return;

    if (param_3 == 0) {
        edi = FIELD(int32_t, self, 0x118);
    } else if (param_2 == -1) {
        if (FIELD(int32_t, self, 0x114) != -1)
            edi = 1;
        else
            edi = FIELD(int32_t, self, 0x118) % 7 + 1;
    } else if (param_2 <= 6 || param_2 > 8) {
        if (FIELD(int32_t, self, 0x114) == param_2)
            edi = FIELD(int32_t, self, 0x118) % 6 + 1;
        else
            edi = 2;
    } else {
        edi = 1;
    }

    idx = (int32_t)((uint32_t)param_2 + 1u);
    FIELD(int32_t, mgr, 0xfc) = param_2;
    switch (param_2) {
    case 3:
        idx = 6;
        break;
    case 7:
    case 8:
        idx = param_2 - 3;
        break;
    case -1:
        idx = 0;
        break;
    default:
        break;
    }

    CALL(Label_SetCell, self + 0x3b34, idx);
    CALL(Label_SetCell, self + 0x3c0c, edi - 1);

    obj = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x228);

    if (param_2 != -1) {
        CALL(DeckTable_SortListSimple, obj, 3u, 7u, 0u, 0u);
        CALL(DeckTable_FilterList, obj, 3, (uint32_t)param_2);
        FIELD(int32_t, obj, 0x10c) = 0;
        CALL(DeckTable_SortListSimple, obj, 3u, (uint32_t)edi, 0u, 0u);
        CALL(DeckTable_SortListSimple, obj, 3u, (edi == 2) ? 6u : 2u, 0u, 1u);
    } else {
        CALL(DeckTable_FilterList, obj, 3, 0xffffffffu);
        if (edi == 1) {
            CALL(DeckTable_SortList, obj, 3u, 1u, 0u, (uint32_t)-1, (uint32_t)-1, (uint32_t)-1, 0u);
        } else {
            CALL(DeckTable_SortList, obj, 3u, 7u, 0u, (uint32_t)-1, (uint32_t)-1, (uint32_t)-1, 0u);
            CALL(DeckTable_SortList, obj, 3u, 1u, 0u, (uint32_t)-2, (uint32_t)-1, (uint32_t)-1, 0u);
            if (edi != 7) {
                CALL(DeckTable_SortList, obj, 3u, (uint32_t)edi, 0u, 7u, 0u, 6u, 0u);
            }
        }
    }

    FIELD(int32_t, self, 0x64) = 0;
    TrunkPanel_ListStale = 1;
    TrunkPanel_ScrollPending = 1;
    FIELD(int32_t, self, 0x114) = param_2;
    FIELD(int32_t, self, 0x118) = edi;
    CALL(TrunkPanel_ScrollToSelection, self, 1u);
}
