#include "../decomp.h"

/* UI state handler: switches on param_2 (0..3), positions the cursor/widgets and sets state at +0xfe8 */
GAME_FN(0x472260, THISCALL, void, sub_472260_472260, (uint32_t self, uint32_t param_2, uint32_t param_3)) {
    uint32_t obj[4];
    uint32_t tmp[4];
    uint32_t l0c[2];
    uint32_t l18[2];
    uint32_t l10[2];

    switch (param_2) {
    case 0: {
        if ((uint8_t)param_3 != 0) {
            CALL_THIS(0x472060, self);
            FIELD(uint8_t, self, 0x2bc) = 0;
            return;
        }
        CALL_THIS(0x471200, self, (uint32_t)obj);
        if (obj[1] == 0) {
            obj[0] = 0x5db8e8;
            CALL_THIS(0x477c30, (uint32_t)obj);
            return;
        }
        {
            uint8_t *p = (uint8_t *)CALL_THIS(0x477c20, (uint32_t)obj);
            ((uint8_t *)tmp)[0] = *p;
            CALL_THIS(0x402850, (uint32_t)tmp, 0);
            CALL_THIS(0x403f40, (uint32_t)tmp, (uint32_t)p, 0, GAME_VAR(uint32_t, 0x5da354));
            CALL_THIS(0x471460, self, tmp[0], tmp[1], tmp[2], tmp[3]);
            FIELD(uint32_t, self, 0x268) = CALL_THIS(0x470fe0, self);
            FIELD(uint32_t, self, 0xfe8) = 0;
            obj[0] = 0x5db8e8;
            CALL_THIS(0x477c30, (uint32_t)obj);
            FIELD(uint8_t, self, 0x2bc) = 0;
        }
        return;
    }
    case 1: {
        if ((uint8_t)param_3 == 0) {
            uint32_t o = FIELD(uint32_t, self, 0x9c);
            CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, o, 0), 4), o, (uint32_t)&param_3, (uint32_t)&param_2);
            CALL_THIS(0x44ecd0, self + 0x2a8, param_3 - FIELD(uint32_t, self, 0x26c));
            FIELD(uint32_t, self, 0xfe8) = 1;
            FIELD(uint8_t, self, 0x2bc) = 1;
            return;
        }
        FIELD(uint32_t, self, 0x2d0) = FIELD(uint32_t, self, 0x2c8);
        {
            uint32_t o = CALL_THIS(0x417f40, self + 0x10, 1);
            CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, o, 0), 0x38), o, (uint32_t)&param_3, (uint32_t)l18);
            CALL_THIS(0x4618f0, self, (uint32_t)&param_2, (uint32_t)l0c);
            CALL_THIS(GAME_VAR(uint32_t, 0x5f33e4) ? 0x47fcb0 : 0x47fcb0,
                      GAME_VAR(uint32_t, 0x5f33e4),
                      (uint32_t)((int32_t)param_2 - (int32_t)param_3 / 2 + 0x3c),
                      l0c[0] + 0xd0);
            FIELD(uint8_t, self, 0x2bc) = 1;
        }
        return;
    }
    case 2: {
        uint32_t o = CALL_THIS(0x417f40, self + 0xe04, 0);
        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, o, 0), 0x38), o, (uint32_t)&param_3, (uint32_t)&param_2);
        CALL_THIS(0x47fcb0, GAME_VAR(uint32_t, 0x5f33e4),
                  FIELD(uint32_t, self, 0xea0) + (uint32_t)((int32_t)param_3 / 2),
                  FIELD(uint32_t, self, 0xea8) + (uint32_t)((int32_t)param_2 / 2));
        FIELD(uint8_t, self, 0x2bc) = 0;
        FIELD(uint32_t, self, 0xfe8) = 2;
        return;
    }
    case 3: {
        uint32_t o = CALL_THIS(0x417f40, self + 0xecc, 0);
        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, o, 0), 0x38), o, (uint32_t)l10, (uint32_t)l18);
        CALL_THIS(0x47fcb0, GAME_VAR(uint32_t, 0x5f33e4),
                  (uint32_t)((int32_t)l10[0] / 2) + FIELD(uint32_t, self, 0xf68),
                  FIELD(uint32_t, self, 0xf70) + (uint32_t)((int32_t)l18[0] / 2));
        FIELD(uint8_t, self, 0x2bc) = 0;
        FIELD(uint32_t, self, 0xfe8) = 3;
        return;
    }
    default:
        return;
    }
}
