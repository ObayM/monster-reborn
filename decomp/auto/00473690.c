#include "../decomp.h"

/* destructor: tears down member arrays/vectors, then the base subobject at +0x10, then calls the base dtor */
GAME_FN(0x473690, THISCALL, uint32_t, QuestionWindow_Destruct, (uint32_t self)) {
    uint32_t edi, esi, end, p, cur, a, b;
    uint8_t *s;
    uint8_t c;

    CALL(Array_DestructEach, self + 0xf0, 200, 2, AT_Button_Destruct);
    end = FIELD(uint32_t, self, 0xe4);
    p = FIELD(uint32_t, self, 0xe0);
    while (p != end) {
        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, p, 0), 0), p, 0);
        p += 0x10;
    }
    CALL(Mem_Free, FIELD(uint32_t, self, 0xe0));
    FIELD(uint32_t, self, 0xe0) = 0;
    FIELD(uint32_t, self, 0xe4) = 0;
    FIELD(uint32_t, self, 0xe8) = 0;

    edi = self + 0x10;
    cur = FIELD(uint32_t, edi, 0x80);
    if (cur != 0) {
        s = (uint8_t *)(cur - 1);
        c = *s;
        if (c == 0 || c == 0xff) {
            CALL(Mem_Free, (uint32_t)s);
        } else {
            *s = (uint8_t)(c - 1);
        }
    }
    FIELD(uint32_t, edi, 0x80) = 0;
    FIELD(uint32_t, edi, 0x84) = 0;
    FIELD(uint32_t, edi, 0x88) = 0;
    FIELD(uint32_t, edi, 0) = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), edi, 0x7fffffff);

    a = FIELD(uint32_t, edi, 0x60);
    b = FIELD(uint32_t, edi, 0x64);
    esi = edi + 0x5c;
    end = CALL(Vector8_MoveObjects, b, b, a);
    CALL(OwnVec_DestroyRange, end, FIELD(uint32_t, esi, 8));
    FIELD(uint32_t, esi, 8) = end;
    p = FIELD(uint32_t, esi, 4);
    while (p != end) {
        CALL(OwnedPtr_Delete, p, 0);
        p += 8;
    }
    CALL(Mem_Free, FIELD(uint32_t, esi, 4));
    FIELD(uint32_t, esi, 4) = 0;
    FIELD(uint32_t, esi, 8) = 0;
    FIELD(uint32_t, esi, 0xc) = 0;
    CALL(AssetList_Destruct, edi);
    return CALL(ScreenObject_Destruct, self);
}
