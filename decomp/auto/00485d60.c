#include "../decomp.h"

/* releases the owned buffers, sub-objects and refcounted strings of an object, then installs its base vtable */
static void ReleaseRefStr_485d60(uint32_t p)
{
    if (p != 0) {
        uint8_t *hdr = (uint8_t *)(p - 1);
        uint8_t c = *hdr;
        if (c == 0 || c == 0xff) {
            CALL(Mem_Free, p - 1);
        } else {
            *hdr = (uint8_t)(c - 1);
        }
    }
}

GAME_FN(0x485d60, THISCALL, void, LanScreen_Destruct, (uint8_t *self)) {
    uint32_t p = *(uint32_t *)(self + 0xbfc);
    uint32_t end = *(uint32_t *)(self + 0xc00);
    while (p != end) {
        uint32_t vtbl = *(uint32_t *)p;
        CALL_THIS(*(uint32_t *)vtbl, p, 0);
        p += 0x10;
    }
    CALL(Mem_Free, *(uint32_t *)(self + 0xbfc));
    *(uint32_t *)(self + 0xbfc) = 0;
    *(uint32_t *)(self + 0xc00) = 0;
    *(uint32_t *)(self + 0xc04) = 0;

    CALL(Pad_Destruct, self + 0x9d8);
    CALL(DirectKeyboard_Destruct, self + 0x7c4);
    CALL(KeyBindings_Destruct, self + 0x1f8);
    *(uint32_t *)(self + 0x11c) = (ADDR(TextLayoutRef_BaseVtable) + 0x30);
    CALL(Font_Destruct, self + 0x19c);
    CALL(Surface_Destruct, self + 0x11c);
    CALL(Vector_Free, self + 0x10c);
    CALL(String_Tidy, self + 0xf4, 1);

    ReleaseRefStr_485d60(*(uint32_t *)(self + 0xc0));
    *(uint32_t *)(self + 0xc0) = 0;
    *(uint32_t *)(self + 0xc4) = 0;
    *(uint32_t *)(self + 0xc8) = 0;

    ReleaseRefStr_485d60(*(uint32_t *)(self + 0xac));
    *(uint32_t *)(self + 0xac) = 0;
    *(uint32_t *)(self + 0xb0) = 0;
    *(uint32_t *)(self + 0xb4) = 0;

    CALL(String_Tidy, self + 0x8c, 1);
    *(uint32_t *)(self + 0x10) = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), self + 0x10, 0x7fffffff);
    CALL(OwnVec_DeleteAll, self + 0x6c);
    CALL(OwnVec_Clear, self + 0x6c);
    CALL(AssetList_Destruct, self + 0x10);
    *(uint32_t *)self = ADDR(Screen_BaseVtable);
}
