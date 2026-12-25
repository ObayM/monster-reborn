#include "../decomp.h"

/* Checks a unit state against card tables and advances a global phase counter. */

static uint16_t AdvancePhaseState_57c6e0(uint16_t state) {
    uint32_t high = ((uint32_t)state & 0xff00u) + 0x100u;
    return (uint16_t)(high ^ ((uint32_t)state & 0x00ffu));
}

GAME_FN(0x57c6e0, CDECLCALL, int32_t, sub_57c6e0, (uint16_t *param_1)) {
    uint16_t flags = param_1[1];
    if ((flags & 0x3000) != 0x2000) {
        return 1;
    }

    uint16_t state = GAME_VAR(uint16_t, 0xa55c8c);
    uint32_t phase = (uint32_t)state >> 8;

    if (phase == 1) {
        if (GAME_VAR(uint16_t, 0xa558b4) == 0) {
            return -1;
        }
        GAME_VAR(uint16_t, 0xa55c8c) =
            AdvancePhaseState_57c6e0(GAME_VAR(uint16_t, 0xa55c8c));
        return 0;
    }

    if (phase == 2) {
        CALL(sub_5bcf00, (uint32_t)(flags & 1), 0xffffu, 1u);
        GAME_VAR(uint16_t, 0xa55c8c) =
            AdvancePhaseState_57c6e0(GAME_VAR(uint16_t, 0xa55c8c));
        return 0;
    }

    if (phase != 0) {
        return 1;
    }

    if (CALL(Field_CountTributes, (uint32_t)(flags & 1), 0xffffffffu) == 0) {
        return -1;
    }

    uint8_t *gbase = (uint8_t *)&GAME_VAR(uint32_t, 0xa55c94);
    int found = 0;
    uint32_t ctl = GAME_VAR(uint32_t, 0xa55c94);

    if ((ctl & 0x7f00u) != 0) {
        int32_t i = 0;
        for (;;) {
            uint8_t kind1 = FIELD(uint8_t, gbase, 2 + i);
            uint16_t old_flags = param_1[1];
            param_1[1] = (uint16_t)(((uint32_t)(kind1 & 0x3f) << 6) |
                                   ((uint32_t)old_flags & 0xf03fu));

            uint8_t kind2 = FIELD(uint8_t, gbase, 2 + i);
            if (kind2 == 0x15 || kind2 == 0x1c) {
                uint32_t key = FIELD(uint32_t, gbase, 0x14 + ((uint32_t)i << 2)) & 0xffu;
                uint32_t mapped = CALL(Card_GetMappedValue, key);
                if ((uint32_t)param_1[0] == mapped) {
                    found = 1;
                }
            }

            uint32_t ctl2 = GAME_VAR(uint32_t, 0xa55c94);
            i++;
            if (!(i < (int32_t)((ctl2 >> 8) & 0x7fu))) {
                break;
            }
        }
    }

    if (!found) {
        uint32_t g = GAME_VAR(uint8_t, Duel_Seats);
        uint32_t bit = (((g >> 1) & 3u) >> (uint32_t)(param_1[1] & 1u)) & 1u;
        if (((~bit) & 1u) != 0) {
            CALL(sub_5bf800, 0x107u);
        }
        return -1;
    }

    uint32_t g = GAME_VAR(uint8_t, Duel_Seats);
    uint32_t bit = (((g >> 1) & 3u) >> (uint32_t)(param_1[1] & 1u)) & 1u;
    if (bit == 0) {
        uint32_t id = (uint32_t)param_1[0];
        uint32_t expanded = CALL(Card_Name, id);
        uint8_t *buf = (uint8_t *)guest_frame() + 0xc;
        CALL(Format_ExpandString, buf, 0x17u, expanded);
        CALL(sub_5bf800, buf);
        CALL(SetGlobalPair_5bf9a0, 1u, 0u);
    } else {
        uint32_t count = CALL(Field_CountMonsters, (uint32_t)(param_1[1] & 1u));
        GAME_VAR(uint16_t, 0xa558b4) = ((int32_t)count > 1) ? 1 : 0;
    }

    GAME_VAR(uint16_t, 0xa55c8c) =
        AdvancePhaseState_57c6e0(GAME_VAR(uint16_t, 0xa55c8c));
    return 0;
}
