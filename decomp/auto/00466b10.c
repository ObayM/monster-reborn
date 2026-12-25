#include "../types/card_tile.h"
#include "../types/image_list.h"
#include "../pictures.h"
#include "../types/surface.h"

/* fills a stack String with a path, ready to be passed on by value */
static void AssignPath_466b10(String *name, uint32_t alloc, const char *text) {
    uint32_t length = 0;
    uint32_t i;
    char *dst;

    name->alloc = (uint8_t)alloc;
    CALL(String_Tidy, name, 0);

    while (text[length] != '\0') length++;
    if ((uint8_t)CALL(String_Reserve, name, length, 1) != 0) {
        dst = name->text;
        for (i = 0; i < length; i++) dst[i] = text[i];
        CALL(String_SetLength, name, length);
    }
}

/* builds a card sprite, the first user also creates the two shared lists of card pictures */
GAME_FN(0x466b10, THISCALL, void, CardSprite_Construct, (CardSprite *self, uint32_t card)) {
    String name;
    uint32_t *words = (uint32_t *)&name;    /* the loaders take the string by value */
    uint8_t alloc;

    self->vtbl = ADDR(CardArt_Vtable);
    uint32_t users = CardArt_Users;
    CardArt_Users = users + 1;
    if (users != 0) {
        self->card = card;
        return;
    }

    Layout *list = (Layout *)CALL(Mem_Alloc, sizeof(Layout));
    if (list != 0) {
        CALL(ImageList_ConstructBase, list);
        CALL(Vector_Construct, &list->list.images);
        list->list.vtbl = ADDR(ImageList_Vtable);
        list->list.has_load_options = 0;
        list->list.load_option_c = 0;
        list->list.load_option_b = 0;
        list->list.load_option_a = 0;
        CALL(Vector_ConstructWithAlloc, &list->name, &alloc);
        list->list.vtbl = ADDR(Layout_Vtable);
    }
    CardArt_FullList = list;

    list = (Layout *)CALL(Mem_Alloc, sizeof(Layout));
    if (list != 0) {
        CALL(ImageList_Construct, list);
        list->name.alloc = (uint8_t)card;
        CALL(String_Tidy, &list->name, 0);
        list->list.vtbl = ADDR(Layout_Vtable);
    }
    CardArt_MiniList = list;

    AssignPath_466b10(&name, card, (const char *)STR(0x5eb89c, "Mege/card/list_card.txt"));
    list = CardArt_FullList;
    VCALL(list, 0, words[0], words[1], words[2], words[3]);

    AssignPath_466b10(&name, card, (const char *)STR(0x5eb884, "Mege/mini/list_card.txt"));
    list = CardArt_MiniList;
    VCALL(list, 0, words[0], words[1], words[2], words[3]);

    uint32_t picture = CALL(ImageList_Get, CardArt_FullList, 0);
    VCALL(picture, SURFACE_GET_SIZE, ADDR(CardArt_FullWidth), ADDR(CardArt_FullHeight));

    list = CardArt_MiniList;
    uint32_t slot = 0;
    VCALL(list->list.ref.obj, 0, &slot);
    VCALL(list, 8, slot, 0xffffffff);
    uint32_t index = slot;
    FIELD(uint32_t *, list, 0x28)[index] = 0;
    void *mini = ((OwnedPtr *)list->list.images.first)[index].ptr;
    VCALL(mini, SURFACE_GET_SIZE, ADDR(CardArt_MiniWidth), ADDR(CardArt_MiniHeight));

    self->card = card;
}
