#include "../types/match.h"
#include "../pictures.h"

/* gets the card list's window ready: its pictures, the two buttons' sizes, and a line of text for each card */
GAME_FN(0x4453d0, THISCALL, void, Prize_InitCardList, (Prize *self))
{
    String text, buttons, folder;
    ImageList *lists = &self->pictures.list;
    uint8_t *unset = (uint8_t *)guest_frame() + 0x12;
    int w, h;

    self->time = 0;
    uint32_t file = CALL(String_Construct, &folder, ADDR(Prize_YouGetPath), unset);
    uint32_t base = CALL(String_Construct, &buttons, STR(0x5eb5e0, "Mege/y/"), unset + 1);
    uint32_t *path = (uint32_t *)(guest_frame() - 16);   /* a string passed by value */
    guest_shift(-16);
    CALL(String_Concat, path, base, file);
    guest_shift(16);
    VCALL(lists, 0x00, path[0], path[1], path[2], path[3]);
    CALL(String_Tidy, &buttons, 1);
    CALL(String_Tidy, &folder, 1);

    int one = self->count == 1;
    FIELD(uint32_t, self, 0xc) = 0x700;
    PICTURE_SIZE(CALL(ImageList_Get, lists, one ? 2 : 5), &w, &h);
    VCALL(&self->title, SURFACE_CREATE_CLEARED, w, h, 1);
    PICTURE_SIZE(CALL(ImageList_Get, lists, 10), &w, &h);
    VCALL(&self->new_mark, SURFACE_CREATE_CLEARED, w, h, 1);

    for (int i = 0; i < self->count; i++) {
        uint8_t *font = (uint8_t *)self + 0xc0 + i * 0xdc;
        CALL(Font_SetFaceByIndex, font, CALL(Language_AdjustId, 1));
        CALL(Font_SetShadowColor, font, -1);
        CALL(Font_SetColor, font, 0xffff);
        CALL(Font_SetHeight, font, 14);
        CALL(Font_SetWeight, font, 700);

        const char *name = (const char *)CALL(Card_Name, (uint16_t)self->cards[i]);
        uint32_t length = 0;
        text.alloc = unset[1];
        text.text = NULL;
        text.length = text.room = 0;
        while (name[length]) {
            length++;
        }
        if ((uint8_t)CALL(String_Reserve, &text, length, 1)) {
            __builtin_memcpy(text.text, name, length);
            CALL(String_SetLength, &text, length);
        }
        CALL(String_Assign, font, &text);
        if (text.text) {
            uint8_t *users = (uint8_t *)text.text - 1;
            if (*users && *users != 0xff) {
                --*users;
            } else {
                CALL(Mem_Free, users);
            }
        }
        CALL(TextSprite_Draw, font - 0x80);
    }
}
