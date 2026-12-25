#include "../decomp.h"

/* UI state handler: switches on event id (0..3), updates cursor positions and UI state fields */
GAME_FN(0x472260, THISCALL, void, ListScreen_SetFocus, (uint32_t self, uint32_t param_2, uint32_t param_3)) {
    uint32_t byval[4];
    uint32_t node[4];   /* table, object, next, prev */
    uint32_t x, y;

    switch (param_2) {
    case 0:
        if ((uint8_t)param_3 != 0) {
            CALL(ListScreen_TakeChosenName, self);
            FIELD(uint8_t, self, 0x2bc) = 0;
            return;
        }
        CALL(ListScreen_GetPointedName, self, node);
        if (node[1] == 0) {
            node[0] = ADDR(SharedRef_StringVtable);
            CALL(SharedRef_ReleaseString, node);
            return;
        }
        {
            uint32_t p = CALL(SharedRef_GetObject, node);
            uint8_t *q = (uint8_t *)byval;

            FIELD(uint8_t, q, 0) = *(uint8_t *)p;
            CALL(String_Tidy, (uint32_t)q, 0);
            CALL(String_AssignSub, (uint32_t)q, p, 0, String_NoPosition);
            CALL(ListScreen_SetName, self,
                      FIELD(uint32_t, q, 0),
                      FIELD(uint32_t, q, 4),
                      FIELD(uint32_t, q, 8),
                      FIELD(uint32_t, q, 12));
            FIELD(uint32_t, self, 0x268) = CALL(ListScreen_RowAtPointer, self);
            FIELD(uint32_t, self, 0xfe8) = 0;
            node[0] = ADDR(SharedRef_StringVtable);
            CALL(SharedRef_ReleaseString, node);
            FIELD(uint8_t, self, 0x2bc) = 0;
        }
        return;

    case 1:
        if ((uint8_t)param_3 == 0) {
            uint32_t o = FIELD(uint32_t, self, 0x9c);
            uint32_t vt = FIELD(uint32_t, o, 0);
            /* the out values land in the argument slots */
            CALL_THIS(FIELD(uint32_t, vt, 4), o, &param_3, &param_2);
            CALL(TextInput_SetCursorAt, self + 0x2a8,
                      param_3 - FIELD(uint32_t, self, 0x26c));
            FIELD(uint32_t, self, 0xfe8) = 1;
            FIELD(uint8_t, self, 0x2bc) = 1;
            return;
        }
        FIELD(uint32_t, self, 0x2d0) = FIELD(uint32_t, self, 0x2c8);
        {
            uint32_t o = CALL(ImageList_Get, self + 0x10, 1);
            uint32_t vt = FIELD(uint32_t, o, 0);

            CALL_THIS(FIELD(uint32_t, vt, 0x38), o, &param_3, &x);
            CALL(Panel_GetPosition, self, &param_2, &y);
            {
                uint32_t a1 = param_2 - (uint32_t)((int32_t)param_3 / 2) + 0x3c;
                uint32_t a2 = y + 0xd0;
                CALL(PointerGlide_Start, Pointer_Object, a1, a2);
            }
            FIELD(uint8_t, self, 0x2bc) = 1;
        }
        return;

    case 2:
        {
            uint32_t o = CALL(ImageList_Get, self + 0xe04, 0);
            uint32_t vt = FIELD(uint32_t, o, 0);
            uint32_t a1;
            uint32_t a2;

            CALL_THIS(FIELD(uint32_t, vt, 0x38), o, &param_3, &param_2);
            a1 = FIELD(uint32_t, self, 0xea0) + (uint32_t)((int32_t)param_3 / 2);
            a2 = FIELD(uint32_t, self, 0xea8) + (uint32_t)((int32_t)param_2 / 2);
            CALL(PointerGlide_Start, Pointer_Object, a1, a2);
            FIELD(uint8_t, self, 0x2bc) = 0;
            FIELD(uint32_t, self, 0xfe8) = 2;
        }
        return;

    case 3:
        {
            uint32_t o = CALL(ImageList_Get, self + 0xecc, 0);
            uint32_t vt = FIELD(uint32_t, o, 0);
            uint32_t a1;
            uint32_t a2;

            CALL_THIS(FIELD(uint32_t, vt, 0x38), o, &x, &y);
            a1 = FIELD(uint32_t, self, 0xf68) + (uint32_t)((int32_t)x / 2);
            a2 = FIELD(uint32_t, self, 0xf70) + (uint32_t)((int32_t)y / 2);
            CALL(PointerGlide_Start, Pointer_Object, a1, a2);
            FIELD(uint8_t, self, 0x2bc) = 0;
            FIELD(uint32_t, self, 0xfe8) = 3;
        }
        return;

    default:
        return;
    }
}
