#include "../decomp.h"

/* clears the old button range and rebuilds the deck filter buttons for the current category */
GAME_FN(0x462730, THISCALL, void, Deck_ResetFilterButtons_462730, (uint8_t *self))
{
    uint32_t begin = FIELD(uint32_t, self, 0xe0);
    uint32_t end = FIELD(uint32_t, self, 0xe4);

    CALL_STD(0x478450, begin, end);
    FIELD(uint32_t, self, 0xe4) = begin;

    int32_t i = 0;
    int32_t count = *(int32_t *)(0x5db790u + (uint32_t)FIELD(int32_t, self, 0xbc) * 4u);
    if (count > 0) {
        uint8_t *elem = self + 0xf0;
        do {
            uint32_t val = CALL_THIS(0x462590, self);

            uint32_t idx1 = (uint32_t)FIELD(int32_t, self, 0xbc);
            uint32_t str = *(uint32_t *)(0x5ebf40u + (idx1 * 7u + (uint32_t)i) * 4u);
            CALL_THIS(0x462430, elem, str, 0x5db008, val, 0, 0);

            uint32_t idx2 = (uint32_t)FIELD(int32_t, self, 0xbc);
            uint32_t vtbl = FIELD(uint32_t, elem, 0);
            uint32_t p = idx2 * 7u + (uint32_t)i;
            int32_t px = *(int32_t *)(0x5db720u + p * 8u) + FIELD(int32_t, self, 0xa0);
            int32_t py = *(int32_t *)(0x5db724u + p * 8u) + FIELD(int32_t, self, 0xa4);
            CALL_THIS(*(uint32_t *)(vtbl + 0x10), elem, px, py);

            FIELD(uint32_t, elem, 0xc) = 0xbba;
            FIELD(uint8_t, elem, 0xc3) = 1;
            CALL_THIS(0x4615d0, self, elem);

            i++;
            elem += 0xc8;
            count = *(int32_t *)(0x5db790u + (uint32_t)FIELD(int32_t, self, 0xbc) * 4u);
        } while (i < count);
    }

    FIELD(uint32_t, self, 0x668) = 0xffffffff;
}
