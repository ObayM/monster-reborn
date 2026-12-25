#include "../decomp.h"

/* handles input/state transitions and selects an entry from the current table */
static __attribute__((noinline)) uint32_t ZeroOf_47f650(uint32_t x) {
    volatile uint32_t t = x;
    return t - x;
}

GAME_FN(0x47f650, THISCALL, uint8_t, CardAlbum_Click, (uint8_t *self)) {
    int32_t state;

    if (FIELD(uint32_t, self, 0x440) != 0)
        return 0;

    if (FIELD(uint8_t, self, 0x43c) != 0) {
        if (FIELD(int32_t, self, 0x42c) == -3) {
            CALL(CardAlbum_SetPage, self, 0xffffffffu, 1u);
            (void)CALL(Sound_Play, 0x10000001u, 0);
        }
        if (FIELD(uint8_t, self, 0x43c) != 0)
            goto check_state;
    }

    if (FIELD(int32_t, self, 0x42c) == -2) {
        CALL(CardAlbum_SetPage, self, 0xffffffffu, 1u);
        (void)CALL(Sound_Play, 0x10000001u, 0);
    }

check_state:
    state = FIELD(int32_t, self, 0x42c);
    if (state == -1) {
        (void)CALL(Sound_Play, 0x10000001u, 0);
        return 1;
    }

    if (state >= 0 && state < 0x32) {
        uint32_t idx = (uint32_t)state + (uint32_t)FIELD(int32_t, self, 0x424) * 50u;
        uint32_t entry;
        uint32_t flagAddr;

        if ((int32_t)idx < 0 || (int32_t)idx >= FIELD(int32_t, self, 0x434))
            return 0;

        entry = *(uint32_t *)(uintptr_t)(FIELD(uint32_t, self, 0x448) + idx * 4u);
        flagAddr = ADDR(Trunk_Cards) + entry * 2u;
        if (*(volatile uint8_t *)(uintptr_t)flagAddr == 0)
            return 0;

        CALL_THIS(((uint32_t *)(uintptr_t)FIELD(uint32_t, self, 0x14))[9], self + 0x14, entry);
        {
            uint16_t flags = *(volatile uint16_t *)(uintptr_t)flagAddr;
            if ((flags & 0x4000u) == 0) {
                flags = (uint16_t)(flags | 0x4000u);
                *(volatile uint16_t *)(uintptr_t)flagAddr = flags;
            }
        }
        return 0;
    }

    if (state == 0x32) {
        int32_t current = FIELD(int32_t, self, 0x424);
        uint32_t v;
        if (current <= 0)
            return 0;
        v = (uint32_t)current - 1u;
        CALL(CardAlbum_SetPage, self, v, 0u);
        (void)CALL(Sound_Play, 0x10000001u, 0);
        (void)ZeroOf_47f650(v);
        return 0;
    }

    if (state == 0x33) {
        int32_t current = FIELD(int32_t, self, 0x424);
        int32_t limit = (int32_t)(FIELD(uint32_t, self, 0x438) - 1u);
        uint32_t v;
        if (current >= limit)
            return 0;
        v = (uint32_t)current + 1u;
        CALL(CardAlbum_SetPage, self, v, 1u);
        (void)CALL(Sound_Play, 0x10000001u, 0);
        (void)ZeroOf_47f650(v);
        return 0;
    }

    return 0;
}
