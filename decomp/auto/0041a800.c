#include "../types/card_info.h"
#include "../pictures.h"

/* initialises the card-list controller and its global loaders and subobjects */
GAME_FN(0x41a800, THISCALL, uint32_t, CardInfo_Construct, (CardInfo *self))
{
    uint8_t empty_alloc = ORIG_STACK(uint8_t, 0x13);

    CALL(ScreenObject_Construct, self, 1);
    self->shown_card = -1;
    self->card = 0;
    self->art_user_vtbl = ADDR(CardArt_Vtable);

    if (CardArt_Users++ == 0) {
        uint32_t full = CALL(Mem_Alloc, 0x8c);
        CardArt_FullList = (Layout *)(full ? CALL(Layout_Construct, full) : 0);

        uint32_t mini = CALL(Mem_Alloc, 0x8c);
        CardArt_MiniList = (Layout *)(mini ? CALL(Layout_Construct, mini) : 0);

        /* the load functions take a std::string by value, so its four words go on as arguments */
        uint32_t full_name[4];
        *(uint8_t *)full_name = empty_alloc;
        CALL(String_Tidy, full_name, 0);
        CALL(String_AssignN, full_name, STR(0x5eb89c, "Mege/card/list_card.txt"),
             __builtin_strlen((char *)STR(0x5eb89c, "Mege/card/list_card.txt")));

        uint32_t vtbl = FIELD(uint32_t, CardArt_FullList, 0);
        CALL_THIS(FIELD(uint32_t, vtbl, 0), CardArt_FullList, full_name[0], full_name[1], full_name[2], full_name[3]);

        uint32_t mini_name[4];
        CALL(String_Construct, mini_name, STR(0x5eb884, "Mege/mini/list_card.txt"), &empty_alloc);
        vtbl = FIELD(uint32_t, CardArt_MiniList, 0);
        CALL_THIS(FIELD(uint32_t, vtbl, 0), CardArt_MiniList, mini_name[0], mini_name[1], mini_name[2], mini_name[3]);

        uint32_t picture = CALL(ImageList_Get, CardArt_FullList, 0);
        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, picture, 0), IMAGELIST_RESET), picture, ADDR(CardArt_FullWidth), ADDR(CardArt_FullHeight));

        picture = CALL(ImageList_Get, CardArt_MiniList, 0);
        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, picture, 0), IMAGELIST_RESET), picture, ADDR(CardArt_MiniWidth), ADDR(CardArt_MiniHeight));
    }

    CALL(ImageList_Construct, &self->pictures.list);
    self->pictures.name.alloc = empty_alloc;
    CALL(String_Tidy, &self->pictures.name, 0);
    self->pictures.list.vtbl = ADDR(Layout_Vtable);

    self->html.alloc = empty_alloc;
    CALL(String_Tidy, &self->html, 0);

    SharedRef *style = &self->style;
    style->obj = 0;
    style->vtbl = (ADDR(TextLayoutRef_BaseVtable) + 0x28);
    style->prev = 0;
    style->next = 0;

    self->text_layout.vtbl = ADDR(TextLayoutRef_BaseVtable);
    CALL(SharedRef_InitTextLayout, &self->text_layout.layout, 0, 0);
    self->text_layout.vtbl = ADDR(TextLayoutRef_Vtable);

    SharedRef local_ref;
    uint32_t factory = TextLayout_Factory;
    uint32_t new_layout = CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, factory, 0), 4), factory, &local_ref);
    CALL(SharedRef_Assign, &self->text_layout.layout, new_layout);
    CALL(SharedRef_DestructTextLayout, &local_ref);
    CALL(TextSprite_Init, self->text_sprite);

    self->vtbl = ADDR(CardInfo_Vtable);
    self->layer = 0xffffff00;

    SharedRef *new_style = (SharedRef *)CALL(TextLayout_CreateStyle, (uint32_t)&local_ref);
    if (style != new_style) {
        CALL_THIS(FIELD(uint32_t, style->vtbl, 4), style);
        if (new_style->next != 0) {
            /* let go of the old style and hang style on the new one's ring of users */
            style->next = new_style;
            style->prev = new_style->prev;
            new_style->prev->next = style;
            new_style->prev = style;
        }
        style->obj = new_style->obj;
    }

    local_ref.vtbl = (ADDR(TextLayoutRef_BaseVtable) + 0x28);
    CALL(SharedRef_Release, &local_ref);
    CALL(ImageList_LoadGameFile, &self->pictures.list, STR(0x5eb8b4, "duel/card/icon.txt"));

    self->name_color = 0xffff;
    self->stats_color = 0xffff;
    self->unknown_1b8 = 0xe;
    self->type_color = 0xff00;
    self->text_color = 0xffffff;

    return (uint32_t)self;
}
