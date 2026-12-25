#include "../decomp.h"

static int32_t SubAndSar4_46cdc0(uint32_t end, uint32_t start) {
    uint32_t d = end - start;
    if (d & 0x80000000u) {
        return (int32_t)((d >> 4) | 0xF0000000u);
    }
    return (int32_t)(d >> 4);
}

/* updates selection state from the object list and notifies the associated subsystem when needed */
GAME_FN(0x46cdc0, THISCALL, void, TrunkPanel_ScrollToSelection, (uint8_t *self, uint32_t flag)) {
    uint8_t *obj = (uint8_t *)(uint32_t)FIELD(uint32_t, self, 0x228);

    if (FIELD(uint32_t, obj, 0x54) == 0) {
        return;
    }
    if ((FIELD(uint32_t, obj, 0x58) - FIELD(uint32_t, obj, 0x54) & 0xfffffff0u) == 0) {
        return;
    }

    if ((flag & 0xffu) != 0) {
        uint32_t target = FIELD(uint32_t, obj, 0x1a4);
        uint32_t found = 0;
        int32_t i = 0;
        uint32_t offset = 0;

        for (;;) {
            int32_t count;
            uint32_t start;

            obj = (uint8_t *)(uint32_t)FIELD(uint32_t, self, 0x228);
            start = FIELD(uint32_t, obj, 0xe4);
            if (start == 0) {
                count = 0;
            } else {
                count = SubAndSar4_46cdc0(FIELD(uint32_t, obj, 0xe8), start);
            }

            if (i >= count) {
                break;
            }

            uint32_t array = FIELD(uint32_t, obj, 0xe4);
            uint32_t entry = FIELD(uint32_t, (uint8_t *)(uint32_t)array, offset + 4);

            if (FIELD(uint32_t, (uint8_t *)(uint32_t)entry, 0) == target) {
                FIELD(uint32_t, obj, 0x1a0) = (uint32_t)i;
                FIELD(uint32_t, obj, 0x1a8) = 3;
                found = 1;
            }

            i++;
            offset += 0x10;
        }

        if (!found) {
            obj = (uint8_t *)(uint32_t)FIELD(uint32_t, self, 0x228);
            FIELD(uint32_t, obj, 0x1a8) = 0xffffffffu;
            FIELD(uint32_t, obj, 0x1a0) = 0xffffffffu;
        }
    }

    uint8_t *global = (uint8_t *)(uint32_t)DeckTable_PointedTile;
    if (global != 0) {
        if (FIELD(uint32_t, global, 0x18) == 3) {
            CALL(TrunkPanel_UpdatePointedCard, self);
        }
        return;
    }

    obj = (uint8_t *)(uint32_t)FIELD(uint32_t, self, 0x228);
    if (FIELD(uint32_t, obj, 0x1a0) == 0xffffffffu) {
        return;
    }
    CALL(TrunkPanel_UpdatePointedCard, self);
}
