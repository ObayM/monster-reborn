#include "../decomp.h"

/* Deck-edit screen init: builds the wallpaper path, sets up the buttons, and checks for a saved deck.ydc */
GAME_FN(0x46e260, THISCALL, uint32_t, DeckEdit_Init, (uint8_t *self)) {
    uint32_t o1[4], o2[4], tmp[4], bt[4], st[4];
    uint8_t dm[2];
    uint32_t s1, s2, r, vt, len, i;
    uint8_t *src, *dst;

    DeckEdit_Current = (uint32_t)self;
    CALL(KeyBindings_IgnoreUntilUpdate, *(uint32_t *)(self + 0xc) + 0x410);
    {
        uint32_t obj = *(uint32_t *)(self + 0xc) + 0x248;
        uint32_t v = *(uint32_t *)obj;
        CALL_THIS(*(uint32_t *)(v + 0x18), obj);
    }

    s1 = CALL(String_Construct, (uint32_t)o1, (uint32_t)STR(0x5ec3d8, "deck_c/kabegami.txt"), (uint32_t)&dm[0]);
    s2 = CALL(String_Construct, (uint32_t)o2, (uint32_t)STR(0x5eb5e0, "Mege/y/"), (uint32_t)&dm[1]);
    CALL(String_Concat, (uint32_t)tmp, s2, s1);
    vt = *(uint32_t *)(self + 0x10);
    CALL_THIS(*(uint32_t *)vt, (uint32_t)(self + 0x10), tmp[0], tmp[1], tmp[2], tmp[3]);
    CALL(String_Tidy, (uint32_t)o2, 1);
    CALL(String_Tidy, (uint32_t)o1, 1);

    CALL(DeckCardInfo_SetMode, (uint32_t)(self + 0xa0), 0);

    r = CALL(Mouse_Get);
    bt[0] = ADDR(SharedRef_InputVtable); bt[1] = r; bt[2] = 0; bt[3] = 0;
    CALL(Button_Load, (uint32_t)(self + 0x5f78), (uint32_t)STR(0x5ec44c, "deck_c/btn_back.txt"), bt[0], bt[1], bt[2], bt[3]);

    r = CALL(Mouse_Get);
    bt[0] = ADDR(SharedRef_InputVtable); bt[1] = r; bt[2] = 0; bt[3] = 0;
    CALL(Button_Load, (uint32_t)(self + 0x6040), (uint32_t)STR(0x5ec438, "deck_c/btn_Save.txt"), bt[0], bt[1], bt[2], bt[3]);

    r = CALL(Mouse_Get);
    bt[0] = ADDR(SharedRef_InputVtable); bt[1] = r; bt[2] = 0; bt[3] = 0;
    CALL(Button_Load, (uint32_t)(self + 0x6108), (uint32_t)STR(0x5ec424, "deck_c/btn_Load.txt"), bt[0], bt[1], bt[2], bt[3]);

    vt = *(uint32_t *)(self + 0x5254);
    *(uint32_t *)(self + 0x535c) = 0;
    *(uint32_t *)(self + 0x52d4) = 0xffffd8f1;
    *(uint8_t *)(self + 0x52d8) = 0;
    CALL_THIS(*(uint32_t *)(vt + 0x68), (uint32_t)(self + 0x5254), 0x1cd, 0x258, 0);

    if (CALL(Save_IsReadOnly) == 0) {
        CALL(Save_Reload);
        ((uint8_t *)st)[0] = dm[1];
        CALL(String_Tidy, (uint32_t)st, 0);
        src = (uint8_t *)STR(0x5eb6dc, "deck.ydc");
        len = 0;
        while (src[len] != 0) len++;
        if ((uint8_t)CALL(String_Reserve, (uint32_t)st, len, 1) != 0) {
            dst = (uint8_t *)st[1];
            for (i = 0; i < len; i++) dst[i] = src[i];
            CALL(String_SetLength, (uint32_t)st, len);
        }
        r = CALL(DeckFile_GetCurrent);
        r = CALL(DeckStore_LoadMyDeck, r, st[0], st[1], st[2], st[3]);
        *(uint8_t *)(self + 0x5360) = ((int32_t)r > 0);
    } else {
        *(uint8_t *)(self + 0x5360) = 0;
    }

    CALL(DeckTable_Load, (uint32_t)(self + 0x536c), 0, 1);
    *(uint32_t *)(self + 0x6b4) = (uint32_t)(self + 0x536c);
    *(uint8_t *)(Game_Instance + 0x389) = 0;
    return CALL(Sound_Play, 0x20000003, 0xf);
}
