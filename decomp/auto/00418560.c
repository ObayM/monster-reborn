#include "../types/asset_list.h"
#include "../types/card_view.h"

static uint32_t TextLength(const char *s) {
    uint32_t n = 0;
    while (s[n] != '\0') n++;
    return n;
}

static void CopyBytes(uint8_t *dst, const uint8_t *src, uint32_t n) {
    volatile uint8_t *d = dst;
    while (n != 0) {
        *d = *src;
        d++;
        src++;
        n--;
    }
}

/* The first user loads the two lists of card pictures and notes how big their first pictures are. */
GAME_FN(0x418560, THISCALL, CardArt *, CardArt_ConstructBase, (CardArt *self)) {
    uint8_t alloc;
    uint32_t words[4];
    String *name = (String *)words;
    uint32_t index, mini_index;

    self->vtbl = ADDR(CardArt_Vtable);
    uint32_t users = CardArt_Users;
    CardArt_Users = users + 1;

    if (users == 0) {
        Layout *full = (Layout *)CALL(Mem_Alloc, sizeof(Layout));
        if (full != NULL) {
            CALL(ImageList_ConstructBase, full);
            CALL(Vector_Construct, &full->list.images);
            full->list.vtbl = ADDR(ImageList_Vtable);
            full->list.has_load_options = 0;
            full->list.load_option_c = 0;
            full->list.load_option_b = 0;
            full->list.load_option_a = 0;
            alloc = ORIG_STACK(uint8_t, 0x13);
            full->name.alloc = alloc;
            CALL(String_Tidy, &full->name, 0);
            full->list.vtbl = ADDR(Layout_Vtable);
        }
        CardArt_FullList = full;

        Layout *mini = (Layout *)CALL(Mem_Alloc, sizeof(Layout));
        if (mini != NULL) {
            CALL(ImageList_ConstructBase, mini);
            CALL(Vector_Construct, &mini->list.images);
            mini->list.vtbl = ADDR(ImageList_Vtable);
            mini->list.has_load_options = 0;
            mini->list.load_option_c = 0;
            mini->list.load_option_b = 0;
            mini->list.load_option_a = 0;
            alloc = ORIG_STACK(uint8_t, 0x13);
            CALL(Vector_ConstructWithAlloc, &mini->name, &alloc);
            mini->list.vtbl = ADDR(Layout_Vtable);
        }

        alloc = ORIG_STACK(uint8_t, 0x13);
        CardArt_MiniList = mini;

        words[0] = 0;
        words[1] = 0;
        words[2] = 0;
        words[3] = 0;
        name->alloc = alloc;
        CALL(String_Tidy, name, 0);
        const char *full_path = (const char *)STR(0x5eb89c, "Mege/card/list_card.txt");
        uint32_t full_length = TextLength(full_path);
        if ((uint8_t)CALL(String_Reserve, name, full_length, 1)) {
            char *text = name->text;
            CopyBytes((uint8_t *)text, (const uint8_t *)full_path, full_length);
            text[full_length] = 0;
            name->length = full_length;
        }
        VCALL(CardArt_FullList, ASSETLIST_LOAD_FROM_FILE, words[0], words[1], words[2], words[3]);

        alloc = ORIG_STACK(uint8_t, 0x13);
        name->alloc = alloc;
        CALL(String_Tidy, name, 0);
        const char *mini_path = (const char *)STR(0x5eb884, "Mege/mini/list_card.txt");
        uint32_t mini_length = TextLength(mini_path);
        if ((uint8_t)CALL(String_Reserve, name, mini_length, 1)) {
            char *text = name->text;
            CopyBytes((uint8_t *)text, (const uint8_t *)mini_path, mini_length);
            text[mini_length] = 0;
            name->length = mini_length;
        }
        VCALL(CardArt_MiniList, ASSETLIST_LOAD_FROM_FILE, words[0], words[1], words[2], words[3]);

        index = 0;
        Layout *full_list = CardArt_FullList;
        VCALL(full_list->list.ref.obj, 0, &index);
        VCALL(full_list, ASSETLIST_USE, index, 0xffffffff);
        FIELD(uint32_t *, full_list, 0x28)[index] = 0;
        void *full_first = ((OwnedPtr *)full_list->list.images.first)[index].ptr;
        VCALL(full_first, SURFACE_GET_SIZE, ADDR(CardArt_FullWidth), ADDR(CardArt_FullHeight));

        mini_index = 0;
        Layout *mini_list = CardArt_MiniList;
        VCALL(mini_list->list.ref.obj, 0, &mini_index);
        VCALL(mini_list, ASSETLIST_USE, mini_index, 0xffffffff);
        FIELD(uint32_t *, mini_list, 0x28)[mini_index] = 0;
        void *mini_first = ((OwnedPtr *)mini_list->list.images.first)[mini_index].ptr;
        VCALL(mini_first, SURFACE_GET_SIZE, ADDR(CardArt_MiniWidth), ADDR(CardArt_MiniHeight));
    }

    return self;
}
