#include "../decomp.h"

/* UI state handler: switches on event id (0..3), updates cursor positions and UI state fields */
GAME_FN(0x472260, THISCALL, void, sub_472260_472260, (uint32_t self, uint32_t param_2, uint32_t param_3)) {
    uint32_t byval[4];
    uint8_t *gf = (uint8_t *)guest_frame();

    switch (param_2) {
    case 0:
        if ((uint8_t)param_3 != 0) {
            CALL_THIS(0x472060, self);
            FIELD(uint8_t, self, 0x2bc) = 0;
            return;
        }
        CALL_THIS(0x471200, self, (uint32_t)(gf + 0x1c));
        if (FIELD(uint32_t, gf, 0x20) == 0) {
            FIELD(uint32_t, gf, 0x1c) = 0x5db8e8;
            CALL_THIS(0x477c30, (uint32_t)(gf + 0x1c));
            return;
        }
        {
            uint32_t p = CALL_THIS(0x477c20, (uint32_t)(gf + 0x1c));
            uint8_t *q = (uint8_t *)byval;

            FIELD(uint32_t, gf, 0x40) = (uint32_t)q;
            FIELD(uint8_t, q, 0) = *(uint8_t *)p;
            CALL_THIS(0x402850, (uint32_t)q, 0);
            CALL_THIS(0x403f40, (uint32_t)q, p, 0, GAME_VAR(uint32_t, 0x5da354));
            CALL_THIS(0x471460, self,
                      FIELD(uint32_t, q, 0),
                      FIELD(uint32_t, q, 4),
                      FIELD(uint32_t, q, 8),
                      FIELD(uint32_t, q, 12));
            FIELD(uint32_t, self, 0x268) = CALL_THIS(0x470fe0, self);
            FIELD(uint32_t, self, 0xfe8) = 0;
            FIELD(uint32_t, gf, 0x1c) = 0x5db8e8;
            CALL_THIS(0x477c30, (uint32_t)(gf + 0x1c));
            FIELD(uint8_t, self, 0x2bc) = 0;
        }
        return;

    case 1:
        if ((uint8_t)param_3 == 0) {
            uint32_t o = FIELD(uint32_t, self, 0x9c);
            uint32_t vt = FIELD(uint32_t, o, 0);
            CALL_THIS(FIELD(uint32_t, vt, 4), o,
                      (uint32_t)(gf + 0x40), (uint32_t)(gf + 0x3c));
            CALL_THIS(0x44ecd0, self + 0x2a8,
                      FIELD(uint32_t, gf, 0x40) - FIELD(uint32_t, self, 0x26c));
            FIELD(uint32_t, self, 0xfe8) = 1;
            FIELD(uint8_t, self, 0x2bc) = 1;
            return;
        }
        FIELD(uint32_t, self, 0x2d0) = FIELD(uint32_t, self, 0x2c8);
        {
            uint32_t o = CALL_THIS(0x417f40, self + 0x10, 1);
            uint32_t vt = FIELD(uint32_t, o, 0);

            CALL_THIS(FIELD(uint32_t, vt, 0x38), o,
                      (uint32_t)(gf + 0x40), (uint32_t)(gf + 0x18));
            CALL_THIS(0x4618f0, self,
                      (uint32_t)(gf + 0x3c), (uint32_t)(gf + 0x0c));
            {
                int32_t v40 = (int32_t)FIELD(uint32_t, gf, 0x40);
                uint32_t a1 = FIELD(uint32_t, gf, 0x3c)
                            - (uint32_t)(v40 / 2) + 0x3c;
                uint32_t a2 = FIELD(uint32_t, gf, 0x0c) + 0xd0;
                CALL_THIS(0x47fcb0, GAME_VAR(uint32_t, 0x5f33e4), a1, a2);
            }
            FIELD(uint8_t, self, 0x2bc) = 1;
        }
        return;

    case 2:
        {
            uint32_t o = CALL_THIS(0x417f40, self + 0xe04, 0);
            uint32_t vt = FIELD(uint32_t, o, 0);
            int32_t v40;
            int32_t v3c;
            uint32_t a1;
            uint32_t a2;

            CALL_THIS(FIELD(uint32_t, vt, 0x38), o,
                      (uint32_t)(gf + 0x40), (uint32_t)(gf + 0x3c));
            v40 = (int32_t)FIELD(uint32_t, gf, 0x40);
            v3c = (int32_t)FIELD(uint32_t, gf, 0x3c);
            a1 = FIELD(uint32_t, self, 0xea0) + (uint32_t)(v40 / 2);
            a2 = FIELD(uint32_t, self, 0xea8) + (uint32_t)(v3c / 2);
            CALL_THIS(0x47fcb0, GAME_VAR(uint32_t, 0x5f33e4), a1, a2);
            FIELD(uint8_t, self, 0x2bc) = 0;
            FIELD(uint32_t, self, 0xfe8) = 2;
        }
        return;

    case 3:
        {
            uint32_t o = CALL_THIS(0x417f40, self + 0xecc, 0);
            uint32_t vt = FIELD(uint32_t, o, 0);
            int32_t v10;
            int32_t v14;
            uint32_t a1;
            uint32_t a2;

            CALL_THIS(FIELD(uint32_t, vt, 0x38), o,
                      (uint32_t)(gf + 0x10), (uint32_t)(gf + 0x14));
            v10 = (int32_t)FIELD(uint32_t, gf, 0x10);
            v14 = (int32_t)FIELD(uint32_t, gf, 0x14);
            a1 = FIELD(uint32_t, self, 0xf68) + (uint32_t)(v10 / 2);
            a2 = FIELD(uint32_t, self, 0xf70) + (uint32_t)(v14 / 2);
            CALL_THIS(0x47fcb0, GAME_VAR(uint32_t, 0x5f33e4), a1, a2);
            FIELD(uint8_t, self, 0x2bc) = 0;
            FIELD(uint32_t, self, 0xfe8) = 3;
        }
        return;

    default:
        return;
    }
}
