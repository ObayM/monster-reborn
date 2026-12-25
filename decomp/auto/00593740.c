#include "../decomp.h"

/* state-machine check that updates param1 and the global state/flags */
GAME_FN(0x593740, CDECLCALL, uint32_t, sub_593740, (volatile uint16_t *p, uint32_t arg2)) {
    uint8_t al = (uint8_t)GAME_VAR(uint16_t, Ask_TargetStep);

    if (al != 0) {
        if (al != 1) {
            uint8_t dl = (uint8_t)(al - 2u);
            dl = (uint8_t)(dl ^ al);
            GAME_VAR(uint16_t, Ask_TargetStep) ^= (uint16_t)dl;

            if (CALL(sub_593530, (uint32_t)p, arg2) != 0) {
                return 1;
            }

            al = (uint8_t)GAME_VAR(uint16_t, Ask_TargetStep);
            dl = (uint8_t)(al + 2u);
            dl = (uint8_t)(dl ^ al);
            GAME_VAR(uint16_t, Ask_TargetStep) ^= (uint16_t)dl;
            return 0;
        }

        if (GAME_VAR(uint16_t, Dialog_Answer) == 0) {
            return 0xffffffffu;
        }

        {
            uint8_t cl = (uint8_t)(al + 1u);
            cl ^= al;
            GAME_VAR(uint16_t, Ask_TargetStep) ^= (uint16_t)cl;
        }
        return 0;
    }

    {
        uint32_t found = 0;
        uint32_t i = 0;

        if ((GAME_VAR(uint32_t, Trigger_State) & 0x7f00u) != 0) {
            do {
                uint8_t type = *(volatile uint8_t *)(Trigger_Kinds + i);
                uint16_t cur = p[1];
                uint16_t nw = (uint16_t)((cur & 0xf03fu) |
                                         ((uint16_t)(type & 0x3fu) << 6));
                p[1] = nw;

                type = *(volatile uint8_t *)(Trigger_Kinds + i);
                if (type == 0x15 || type == 0x1cu) {
                    uint32_t key = (*(volatile uint32_t *)(Trigger_Places + i * 4u)) & 0xffu;
                    uint32_t mapped = CALL(Card_GetMappedValue, key);
                    if ((uint32_t)p[0] == mapped) {
                        found = 1;
                    }
                }

                i++;
            } while ((int32_t)i <
                     (int32_t)((GAME_VAR(uint32_t, Trigger_State) >> 8) & 0x7fu));
        }

        if (found != 0) {
            uint8_t g = GAME_VAR(uint8_t, Duel_Seats);
            uint32_t shift = (uint32_t)(*(volatile uint8_t *)((volatile uint8_t *)p + 2) & 1u);
            uint32_t bit = (((uint32_t)g >> 1) & 3u) >> shift;

            if ((bit & 1u) == 0) {
                CALL(Dialog_SetText, 0x2fu);
                CALL(Dialog_SetKind, 1u, 0u);
            } else {
                GAME_VAR(uint16_t, Dialog_Answer) = 1;
            }

            {
                uint8_t a = (uint8_t)GAME_VAR(uint16_t, Ask_TargetStep);
                uint8_t cl = (uint8_t)(a + 1u);
                cl ^= a;
                GAME_VAR(uint16_t, Ask_TargetStep) ^= (uint16_t)cl;
            }
            return 0;
        }

        {
            uint8_t g = GAME_VAR(uint8_t, Duel_Seats);
            uint32_t shift = (uint32_t)(*(volatile uint8_t *)((volatile uint8_t *)p + 2) & 1u);
            uint32_t bit = (((uint32_t)g >> 1) & 3u) >> shift;

            if ((bit & 1u) == 0) {
                CALL(Dialog_SetText, 0x107u);
            }
        }
    }

    return 0xffffffffu;
}
