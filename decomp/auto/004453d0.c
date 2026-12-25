#include "../pictures.h"

/* gets the card list's window ready: its pictures, the two buttons' sizes, and a line of text for each card */
GAME_FN(0x4453d0, THISCALL, void, Prize_InitCardList, (uint8_t *self))
{
    struct { uint8_t alloc; char *text; uint32_t len, room; } text, buttons, folder;
    uint8_t *lists = self + 0x4d8, *unset = (uint8_t *)guest_frame() + 0x12;
    int w, h;
    FIELD(uint32_t, self, 0x10) = 0;
    uint32_t a = CALL(String_Construct, &folder, ADDR(Prize_YouGetPath), unset), b = CALL(String_Construct, &buttons, STR(0x5eb5e0, "Mege/y/"), unset + 1);
    uint32_t *path = (uint32_t *)(guest_frame() - 16);   /* a string passed by value */
    guest_shift(-16);
    CALL(String_Concat, path, b, a);
    guest_shift(16);
    CALL_THIS(VIRTUAL(lists, 0), lists, path[0], path[1], path[2], path[3]);
    CALL(String_Tidy, &buttons, 1);
    CALL(String_Tidy, &folder, 1);

    int one = FIELD(int, self, 0x1c) == 1;
    FIELD(uint32_t, self, 0xc) = 0x700;
    PICTURE_SIZE(CALL(ImageList_Get, lists, one ? 2 : 5), &w, &h);
    CALL_THIS(VIRTUAL(self + 0x3d8, 0x68), self + 0x3d8, w, h, 1);
    PICTURE_SIZE(CALL(ImageList_Get, lists, 10), &w, &h);
    CALL_THIS(VIRTUAL(self + 0x458, 0x68), self + 0x458, w, h, 1);

    for (int i = 0; i < FIELD(int, self, 0x1c); i++) {
        uint8_t *line = self + 0xc0 + i * 0xdc;
        CALL(Font_SetFaceByIndex, line, CALL(Language_AdjustId, 1));
        CALL(Font_SetShadowColor, line, -1);
        CALL(Font_SetColor, line, 0xffff);
        CALL(Font_SetHeight, line, 14);
        CALL(Font_SetWeight, line, 700);
        const char *name = (const char *)CALL(Card_Name, FIELD(uint16_t, self, 0x20 + i * 4));
        uint32_t n = 0;
        text.alloc = unset[1];
        text.text = 0;
        text.len = text.room = 0;
        while (name[n]) n++;
        if ((uint8_t)CALL(String_Reserve, &text, n, 1)) { __builtin_memcpy(text.text, name, n); CALL(String_SetLength, &text, n); }
        CALL(String_Assign, line, &text);
        if (text.text) {
            uint8_t *users = (uint8_t *)text.text - 1;
            if (*users && *users != 0xff) --*users; else CALL(Mem_Free, users);
        }
        CALL(TextSprite_Draw, line - 0x80);
    }
}
