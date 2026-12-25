#include "../decomp.h"

/* updates an entity's state or invokes a position callback based on a global vtable query */
GAME_FN(0x466e80, THISCALL, void, DeckTable_MoveTile, (uint32_t self, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4)) {
    uint32_t arg2_orig = arg2;
    uint32_t base = *(uint32_t *)(arg2_orig + 4);
    uint32_t uVar1 = *(uint32_t *)(base + 0x50);

    uint32_t local4 = self;
    uint32_t slot_arg2 = arg2_orig;

    uint32_t obj = (uint32_t)Mouse_Object;
    uint32_t vtbl = *(uint32_t *)obj;
    uint32_t fn = *(uint32_t *)(vtbl + 4);
    CALL_THIS(fn, obj, &local4, &slot_arg2);

    if (*(uint32_t *)arg3 == 3) {
        CALL(DeckTable_ChangeCount, self, uVar1, 3, 1);
        if ((uint8_t)arg4 == 0) {
            uint32_t b2 = *(uint32_t *)(arg2_orig + 4);
            CALL(DeckTable_AddFlyingTile, self + 0xbe0, uVar1,
                      *(uint32_t *)(b2 + 0x54),
                      *(uint32_t *)(b2 + 0x58), 0x384, 0x12c);
        }
    } else {
        uint32_t iVar3 = CALL(DeckTable_AddTile, self, uVar1, arg3, 1);
        if (*(uint32_t *)arg3 != arg1) {
            uint32_t v5 = *(uint32_t *)(arg2_orig + 4);
            uint32_t x, y;
            if ((uint8_t)arg4 == 0) {
                y = *(uint32_t *)(v5 + 0x58);
                x = *(uint32_t *)(v5 + 0x54);
            } else {
                y = *(uint32_t *)(v5 + 0x8c) + slot_arg2;
                x = *(uint32_t *)(v5 + 0x88) + local4;
            }
            *(uint32_t *)(iVar3 + 0x20) = 0;
            *(uint8_t *)(iVar3 + 0x84) = 1;
            *(uint32_t *)(iVar3 + 0x5c) = x;
            *(uint32_t *)(iVar3 + 0x54) = x;
            *(uint32_t *)(iVar3 + 0x64) = x;
            *(uint32_t *)(iVar3 + 0x60) = y;
            *(uint32_t *)(iVar3 + 0x58) = y;
            *(uint32_t *)(iVar3 + 0x68) = y;
            *(uint32_t *)(iVar3 + 0x80) = 0x100;
            *(uint8_t *)(iVar3 + 0x1d) = 1;
        }
    }

    if (arg1 == 3) {
        CALL(DeckTable_ChangeCount, self, uVar1, 3, 0xffffffff);
    } else if (*(uint32_t *)arg3 != arg1) {
        CALL(DeckTable_RemoveTile, self, arg2_orig, arg1);
    }
}
