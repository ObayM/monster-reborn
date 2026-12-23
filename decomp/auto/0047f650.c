#include "../decomp.h"

/* handles input/state transitions and selects an entry from the current table */
GAME_FN(0x47f650, THISCALL, uint32_t, sub_47f650, (uint8_t *self)) {
    int32_t state;
    int32_t idx;

    if (FIELD(uint32_t, self, 0x440) != 0) {
        return 0;
    }

    if (FIELD(uint8_t, self, 0x43c) != 0) {
        if (FIELD(int32_t, self, 0x42c) == -3) {
            CALL_THIS(0x47f610, self, 0xffffffffu, 1u);
            CALL_CDECL(0x5c03d0, 0x10000001u, 0);
        }
        if (FIELD(uint8_t, self, 0x43c) != 0) {
            goto check_state;
        }
    }

    if (FIELD(int32_t, self, 0x42c) == -2) {
        CALL_THIS(0x47f610, self, 0xffffffffu, 1u);
        CALL_CDECL(0x5c03d0, 0x10000001u, 0);
    }

check_state:
    state = FIELD(int32_t, self, 0x42c);
    if (state == -1) {
        CALL_CDECL(0x5c03d0, 0x10000001u, 0);
        return 1;
    }

    if (state >= 0 && state < 0x32) {
        idx = (int32_t)((uint32_t)state +
                        (uint32_t)FIELD(int32_t, self, 0x424) * 50u);
        if (idx >= 0 && idx < FIELD(int32_t, self, 0x434)) {
            uint8_t *table = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x448);
            uint32_t entry = *(uint32_t *)(table + (uint32_t)idx * 4u);
            uint8_t *flagAddr = (uint8_t *)0xa53ccc + entry * 2u;

            if (*flagAddr != 0) {
                uint32_t vtable = FIELD(uint32_t, self, 0x14);
                uint16_t flags;

                CALL_THIS(((uint32_t *)(uintptr_t)vtable)[9], self + 0x14, entry);

                flags = *(uint16_t *)flagAddr;
                if ((flags & 0x4000) == 0) {
                    *(uint16_t *)flagAddr = (uint16_t)(flags | 0x4000);
                }
            }
        }
        return 0;
    }

    if (state == 0x32) {
        int32_t current = FIELD(int32_t, self, 0x424);
        if (current <= 0) {
            return 0;
        }
        CALL_THIS(0x47f610, self, (uint32_t)((uint32_t)current - 1u), 0u);
        CALL_CDECL(0x5c03d0, 0x10000001u, 0);
        return 0;
    }

    if (state == 0x33) {
        int32_t current = FIELD(int32_t, self, 0x424);
        int32_t limit = (int32_t)((uint32_t)FIELD(int32_t, self, 0x438) - 1u);
        if (current >= limit) {
            return 0;
        }
        CALL_THIS(0x47f610, self, (uint32_t)((uint32_t)current + 1u), 1u);
        CALL_CDECL(0x5c03d0, 0x10000001u, 0);
        return 0;
    }

    return 0;
}
