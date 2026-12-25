#include "../decomp.h"

/* scans two card/ID tables for matching entries and invokes FUN_5695e0 for each hit */
GAME_FN(0x56ad50, CDECLCALL, void, sub_56ad50, (const uint32_t *param)) {
    uint32_t value = *param;
    uint32_t derived = ((value >> 12) & 1) + (((value >> 24) & 0x7f) << 1);

    for (uint32_t outer = 0; outer < 2; outer++) {
        uint32_t pair = outer & 1;
        int32_t esiVal = 0x168;
        uint32_t middle = 5;
        uint8_t *base1 = (uint8_t *)SpellPlace_State + pair * 0xd44;

        while (esiVal <= 0x2d0) {
            uint32_t id = CALL(Card_Kind, (uint32_t)(*(uint16_t *)(base1 - 0x8c) & 0xfff));
            if ((uint16_t)id == 0x48a) {
                uint32_t x = *(uint32_t *)base1;
                uint32_t b = (uint32_t)*(uint8_t *)(base1 - 0x86);
                if ((((b >> 1) & ~(x >> 5) & ~(x >> 1)) & 1) != 0) {
                    int32_t j = (int32_t)(uint32_t)*(uint16_t *)(base1 - 0x82) - 1;
                    if (j >= 0) {
                        uint8_t *pb = (uint8_t *)Place_LinkKind + (uint32_t)esiVal * 2 + pair * 0xd44 + (uint32_t)j * 2;
                        do {
                            if ((*pb & 0x0f) == 0x0b) {
                                uint32_t iid = CALL(Card_FromKind, 0x48a);
                                if (*(uint16_t *)(pb - 0x40) == (uint16_t)iid) {
                                    if ((uint32_t)pb[1] == derived) {
                                        CALL(Place_RemoveLink, outer, middle, (uint32_t)j);
                                    }
                                }
                            }
                            j--;
                            pb -= 2;
                        } while (j >= 0);
                    }
                }
            }
            esiVal += 0x48;
            base1 += 0x90;
            middle++;
        }
    }
}
