#include "../decomp.h"

/* drains a block list, destroying embedded link nodes and releasing each block */
GAME_FN(0x55c660, THISCALL, void, SceneStack_ClearHistory, (uint8_t *self))
{
    while (FIELD(uint32_t, self, 0x2c) != 0) {
        uint8_t *cur = (uint8_t *)FIELD(uint32_t, self, 0x0c);
        FIELD(uint32_t, self, 0x0c) = (uint32_t)(cur + 0x14);
        FIELD(uint32_t, cur, 0x00) = STR(0x5da678, "@'A");

        uint32_t link = FIELD(uint32_t, cur, 0x08);
        if (link != 0) {
            if ((uint8_t *)link != cur) {
                uint32_t ecx = FIELD(uint32_t, cur, 0x0c);
                FIELD(uint32_t, (uint8_t *)link, 0x0c) = ecx;

                uint32_t edx = FIELD(uint32_t, cur, 0x0c);
                uint32_t eax = FIELD(uint32_t, cur, 0x08);
                FIELD(uint32_t, (uint8_t *)edx, 0x08) = eax;
            } else {
                uint32_t obj = FIELD(uint32_t, cur, 0x04);
                if (obj != 0) {
                    uint32_t vtbl = FIELD(uint32_t, (uint8_t *)obj, 0x00);
                    uint32_t fn = FIELD(uint32_t, (uint8_t *)vtbl, 0x1c);
                    CALL_THIS(fn, (void *)obj, 1);
                }
            }
            FIELD(uint32_t, cur, 0x0c) = 0;
            FIELD(uint32_t, cur, 0x08) = 0;
        }

        FIELD(uint32_t, cur, 0x04) = 0;
        FIELD(uint32_t, cur, 0x00) = ADDR(SharedRef_BaseVtable);

        uint32_t count = FIELD(uint32_t, self, 0x2c) - 1;
        FIELD(uint32_t, self, 0x2c) = count;

        if (count == 0 || FIELD(uint32_t, self, 0x0c) == FIELD(uint32_t, self, 0x08)) {
            uint32_t slot = FIELD(uint32_t, self, 0x10);
            FIELD(uint32_t, self, 0x10) = slot + 4;

            uint32_t block = FIELD(uint32_t, (uint8_t *)slot, 0x00);
            CALL(Mem_Free, block);

            if (FIELD(uint32_t, self, 0x2c) == 0) {
                FIELD(uint32_t, self, 0x04) = 0;
                FIELD(uint32_t, self, 0x08) = 0;
                FIELD(uint32_t, self, 0x0c) = 0;
                FIELD(uint32_t, self, 0x10) = 0;
                FIELD(uint32_t, self, 0x14) = 0;
                FIELD(uint32_t, self, 0x18) = 0;
                FIELD(uint32_t, self, 0x1c) = 0;
                FIELD(uint32_t, self, 0x20) = 0;

                uint32_t p24 = FIELD(uint32_t, self, 0x24);
                CALL(Mem_Free, p24);
            } else {
                uint32_t nextSlot = FIELD(uint32_t, self, 0x10);
                uint32_t nextBlock = FIELD(uint32_t, (uint8_t *)nextSlot, 0x00);

                FIELD(uint32_t, self, 0x04) = nextBlock;
                FIELD(uint32_t, self, 0x08) = nextBlock + 0xff0;
                FIELD(uint32_t, self, 0x0c) = nextBlock;
                FIELD(uint32_t, self, 0x10) = nextSlot;
            }
        }
    }
}
