#include "../decomp.h"

/* destructor for a large object: releases two shared refs, then tears down embedded sub-objects */
static void SharedRefDtor_484e50(uint32_t *p, uint32_t vt) {
    uint32_t *nx;
    p[0] = vt;
    nx = (uint32_t *)p[2];
    if (nx) {
        if (nx == p) {
            if (p[1]) {
                CALL_THIS(*(uint32_t *)FIELD(uint32_t, p[1], 0), p[1], 1);
            }
        } else {
            nx[3] = p[3];
            FIELD(uint32_t, p[3], 8) = p[2];
        }
        p[3] = 0;
        p[2] = 0;
    }
    p[1] = 0;
    p[0] = ADDR(BaseRef_Vtable);
}

static void SubObjDtor_484e50(uint32_t esi) {
    CALL(String_Tidy, esi + 0x7c, 1);
    FIELD(uint32_t, esi, 0) = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), esi, 0x7fffffff);
    CALL(OwnVec_DeleteAll, esi + 0x5c);
    CALL(OwnVec_Clear, esi + 0x5c);
    CALL(AssetList_Destruct, esi);
}

GAME_FN(0x484e50, THISCALL, void, TitleScreen_Destruct, (uint32_t self)) {
    SharedRefDtor_484e50((uint32_t *)(self + 0x1b4), ADDR(MessageBoxRef_Vtable));
    SharedRefDtor_484e50((uint32_t *)(self + 0x1a4), ADDR(FileWindowRef_Vtable));
    FIELD(uint32_t, self, 0x13c) = ADDR(Control_Vtable);
    FIELD(uint32_t, self, 0x140) = ADDR(MouseRef_Vtable);
    CALL(SharedRef_Unlink, self + 0x140);
    FIELD(uint32_t, self, 0x140) = ADDR(BaseRef_Vtable);
    SubObjDtor_484e50(self + 0xb0);
    SubObjDtor_484e50(self + 0x24);
    FIELD(uint32_t, self, 0) = ADDR(Screen_BaseVtable);
}
