#include "../decomp.h"

/* UI state handler: switches on event id (0..3), updates cursor positions and UI state fields */
GAME_FN(0x472260, THISCALL, void, sub_472260, (uint32_t self, uint32_t param_2, uint32_t param_3)) {
    uint32_t byval[4];
    uint32_t node[4];   /* table, object, next, prev */
    uint32_t x, y;

    switch (param_2) {
    case 0:
        if ((uint8_t)param_3 != 0) {
            CALL(sub_472060, self);
            FIELD(uint8_t, self, 0x2bc) = 0;
            return;
        }
        CALL(sub_471200, self, node);
        if (node[1] == 0) {
            node[0] = 0x5db8e8;
            CALL(SharedRef_Release_477c30, node);
            return;
        }
        {
            uint32_t p = CALL(sub_477c20, node);
            uint8_t *q = (uint8_t *)byval;

            FIELD(uint8_t, q, 0) = *(uint8_t *)p;
            CALL(RefString_Release, (uint32_t)q, 0);
            CALL(String_AssignSub, (uint32_t)q, p, 0, GAME_VAR(uint32_t, String_NoPosition));
            CALL(sub_471460, self,
                      FIELD(uint32_t, q, 0),
                      FIELD(uint32_t, q, 4),
                      FIELD(uint32_t, q, 8),
                      FIELD(uint32_t, q, 12));
            FIELD(uint32_t, self, 0x268) = CALL(sub_470fe0, self);
            FIELD(uint32_t, self, 0xfe8) = 0;
            node[0] = 0x5db8e8;
            CALL(SharedRef_Release_477c30, node);
            FIELD(uint8_t, self, 0x2bc) = 0;
        }
        return;

    case 1:
        if ((uint8_t)param_3 == 0) {
            uint32_t o = FIELD(uint32_t, self, 0x9c);
            uint32_t vt = FIELD(uint32_t, o, 0);
            /* the out values land in the argument slots */
            CALL_THIS(FIELD(uint32_t, vt, 4), o, &param_3, &param_2);
            CALL(Ecd_SelectNearestIndex, self + 0x2a8,
                      param_3 - FIELD(uint32_t, self, 0x26c));
            FIELD(uint32_t, self, 0xfe8) = 1;
            FIELD(uint8_t, self, 0x2bc) = 1;
            return;
        }
        FIELD(uint32_t, self, 0x2d0) = FIELD(uint32_t, self, 0x2c8);
        {
            uint32_t o = CALL(sub_417f40, self + 0x10, 1);
            uint32_t vt = FIELD(uint32_t, o, 0);

            CALL_THIS(FIELD(uint32_t, vt, 0x38), o, &param_3, &x);
            CALL(sub_4618f0, self, &param_2, &y);
            {
                uint32_t a1 = param_2 - (uint32_t)((int32_t)param_3 / 2) + 0x3c;
                uint32_t a2 = y + 0xd0;
                CALL(sub_47fcb0, GAME_VAR(uint32_t, Pointer_Object), a1, a2);
            }
            FIELD(uint8_t, self, 0x2bc) = 1;
        }
        return;

    case 2:
        {
            uint32_t o = CALL(sub_417f40, self + 0xe04, 0);
            uint32_t vt = FIELD(uint32_t, o, 0);
            uint32_t a1;
            uint32_t a2;

            CALL_THIS(FIELD(uint32_t, vt, 0x38), o, &param_3, &param_2);
            a1 = FIELD(uint32_t, self, 0xea0) + (uint32_t)((int32_t)param_3 / 2);
            a2 = FIELD(uint32_t, self, 0xea8) + (uint32_t)((int32_t)param_2 / 2);
            CALL(sub_47fcb0, GAME_VAR(uint32_t, Pointer_Object), a1, a2);
            FIELD(uint8_t, self, 0x2bc) = 0;
            FIELD(uint32_t, self, 0xfe8) = 2;
        }
        return;

    case 3:
        {
            uint32_t o = CALL(sub_417f40, self + 0xecc, 0);
            uint32_t vt = FIELD(uint32_t, o, 0);
            uint32_t a1;
            uint32_t a2;

            CALL_THIS(FIELD(uint32_t, vt, 0x38), o, &x, &y);
            a1 = FIELD(uint32_t, self, 0xf68) + (uint32_t)((int32_t)x / 2);
            a2 = FIELD(uint32_t, self, 0xf70) + (uint32_t)((int32_t)y / 2);
            CALL(sub_47fcb0, GAME_VAR(uint32_t, Pointer_Object), a1, a2);
            FIELD(uint8_t, self, 0x2bc) = 0;
            FIELD(uint32_t, self, 0xfe8) = 3;
        }
        return;

    default:
        return;
    }
}
